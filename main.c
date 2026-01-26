#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

#define CREDENTIAL_FILE "credentials.txt"
#define STUDENT_FILE    "students.txt"

struct student {
    int roll;
    char name[50];
    float marks;
};

char currentUser[20];
char currentRole[20];

/* Function Declarations */
void createCredentials();
int loginSystem();
void mainMenu();
void adminMenu();
void userMenu();
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void inputHidden(char *password, int maxLen);

/* ---------------------------------------------------------
   MAIN FUNCTION
--------------------------------------------------------- */
int main(void) {
    createCredentials();

    if (loginSystem()) {
        printf("\nLogin successful. Welcome, %s (%s)\n", currentUser, currentRole);
        mainMenu();
    } else {
        printf("Login failed! Exiting...\n");
    }
    return 0;
}

/* ---------------------------------------------------------
   PASSWORD INPUT (CROSS PLATFORM)
--------------------------------------------------------- */
void inputHidden(char *password, int maxLen) {
    int i = 0;
    char ch;

#ifdef _WIN32
    while (1) {
        ch = _getch();
        if (ch == 13) break;          // Enter
        if (ch == 8 && i > 0) {       // Backspace
            i--;
            printf("\b \b");
        } else if (i < maxLen - 1) {
            password[i++] = ch;
            printf("*");
        }
    }
#else
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    while ((ch = getchar()) != '\n' && i < maxLen - 1) {
        password[i++] = ch;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
#endif

    password[i] = '\0';
    printf("\n");
}

/* ---------------------------------------------------------
   CREATE CREDENTIALS
--------------------------------------------------------- */
void createCredentials() {
    char choice;
    char user[20], pass[20], role[10];

    printf("Do you want to create/add login credentials? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        FILE *check = fopen(CREDENTIAL_FILE, "r");
        int exists = (check != NULL);
        if (check) fclose(check);

        printf("Enter username: ");
        scanf("%s", user);

        printf("Enter password: ");
        scanf("%s", pass);

        printf("Enter role (admin/user): ");
        scanf("%s", role);

        FILE *fp = exists ? fopen(CREDENTIAL_FILE, "a") : fopen(CREDENTIAL_FILE, "w");
        if (!fp) return;

        fprintf(fp, "%s %s %s\n", user, pass, role);
        fclose(fp);
        printf("Credentials saved.\n");
    }

    FILE *f = fopen(STUDENT_FILE, "a");
    if (f) fclose(f);
}

/* ---------------------------------------------------------
   LOGIN SYSTEM
--------------------------------------------------------- */
int loginSystem() {
    char username[20], password[20];
    char fileUser[20], filePass[20], fileRole[20];

    printf("\n============== LOGIN ==============\n");
    printf("Enter username: ");
    scanf("%s", username);
    while (getchar() != '\n');

    printf("Enter password: ");
    inputHidden(password, sizeof(password));

    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (!fp) {
        printf("Credential file missing!\n");
        return 0;
    }

    while (fscanf(fp, "%s %s %s", fileUser, filePass, fileRole) != EOF) {
        if (strcmp(username, fileUser) == 0 &&
            strcmp(password, filePass) == 0) {

            strcpy(currentUser, fileUser);
            strcpy(currentRole, fileRole);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}


/* ---------------------------------------------------------
   MAIN MENU (ADMIN / USER CHECK)
--------------------------------------------------------- */
void mainMenu() {
    if (strcmp(currentRole, "admin") == 0)
        adminMenu();
    else
        userMenu();
}


/* ---------------------------------------------------------
   ADMIN MENU
--------------------------------------------------------- */
void adminMenu() {
    int ch;
    while (1) {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: addStudent();      break;
            case 2: displayStudents(); break;
            case 3: searchStudent();   break;
            case 4: updateStudent();   break;
            case 5: deleteStudent();   break;
            case 6: return;
            default: printf("Invalid choice!\n");
        }
    }
}


/* ---------------------------------------------------------
   USER MENU
--------------------------------------------------------- */
void userMenu() {
    int ch;
    while (1) {
        printf("\n===== USER MENU =====\n");
        printf("1. Display Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: displayStudents(); break;
            case 2: searchStudent();   break;
            case 3: return;
            default: printf("Invalid choice!\n");
        }
    }
}


/* ---------------------------------------------------------
   ADD STUDENT (NAME WITH SPACES)
--------------------------------------------------------- */
void addStudent() {
    struct student st;
    FILE *fp = fopen(STUDENT_FILE, "a");

    if (!fp) {
        printf("Error opening student file!\n");
        return;
    }

    printf("Enter roll number: ");
    scanf("%d", &st.roll);
    while (getchar() != '\n');

    printf("Enter full name: ");
    fgets(st.name, sizeof(st.name), stdin);
    st.name[strcspn(st.name, "\n")] = '\0';

    printf("Enter marks: ");
    scanf("%f", &st.marks);

    fprintf(fp, "%d|%s|%.2f\n", st.roll, st.name, st.marks);
    fclose(fp);

    printf("Student added.\n");
}


/* ---------------------------------------------------------
   DISPLAY ALL STUDENTS
--------------------------------------------------------- */
void displayStudents() {
    struct student st;
    FILE *fp = fopen(STUDENT_FILE, "r");
    char line[200];

    if (!fp) {
        printf("Error opening student file!\n");
        return;
    }

    printf("\nRoll\tName\t\tMarks\n");
    printf("--------------------------------------\n");

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%49[^|]|%f", &st.roll, st.name, &st.marks) == 3) {
            printf("%d\t%s\t%.2f\n", st.roll, st.name, st.marks);
        }
    }

    fclose(fp);
}


/* ---------------------------------------------------------
   SEARCH STUDENT BY ROLL
--------------------------------------------------------- */
void searchStudent() {
    int roll;
    struct student st;
    FILE *fp = fopen(STUDENT_FILE, "r");
    char line[200];
    int found = 0;

    if (!fp) {
        printf("Error opening student file!\n");
        return;
    }

    printf("Enter roll number: ");
    scanf("%d", &roll);

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%49[^|]|%f", &st.roll, st.name, &st.marks) == 3) {
            if (st.roll == roll) {
                printf("\nFound: %d | %s | %.2f\n", st.roll, st.name, st.marks);
                found = 1;
                break;
            }
        }
    }

    if (!found) printf("Student not found.\n");
    fclose(fp);
}


/* ---------------------------------------------------------
   UPDATE STUDENT RECORD
--------------------------------------------------------- */
void updateStudent() {
    int roll;
    struct student st;
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *tmp = fopen("temp.txt", "w");
    char line[200];
    int found = 0;

    if (!fp || !tmp) {
        printf("Error opening file!\n");
        if (fp) fclose(fp);
        if (tmp) fclose(tmp);
        return;
    }

    printf("Enter roll number: ");
    scanf("%d", &roll);
    while (getchar() != '\n');

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%49[^|]|%f", &st.roll, st.name, &st.marks) == 3) {

            if (st.roll == roll) {
                found = 1;

                printf("Enter new name: ");
                fgets(st.name, sizeof(st.name), stdin);
                st.name[strcspn(st.name, "\n")] = '\0';

                printf("Enter new marks: ");
                scanf("%f", &st.marks);
                while (getchar() != '\n');
            }

            fprintf(tmp, "%d|%s|%.2f\n", st.roll, st.name, st.marks);
        }
    }

    fclose(fp);
    fclose(tmp);

    if (found) {
        remove(STUDENT_FILE);
        rename("temp.txt", STUDENT_FILE);
        printf("Record updated.\n");
    } else {
        remove("temp.txt");
        printf("Roll not found.\n");
    }
}


/* ---------------------------------------------------------
   DELETE STUDENT RECORD
--------------------------------------------------------- */
void deleteStudent() {
    int roll;
    struct student st;
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *tmp = fopen("temp.txt", "w");
    char line[200];
    int found = 0;

    if (!fp || !tmp) {
        printf("Error opening file!\n");
        if (fp) fclose(fp);
        if (tmp) fclose(tmp);
        return;
    }

    printf("Enter roll number: ");
    scanf("%d", &roll);

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%49[^|]|%f", &st.roll, st.name, &st.marks) == 3) {
            if (st.roll == roll) {
                found = 1;
                continue;
            }
            fprintf(tmp, "%d|%s|%.2f\n", st.roll, st.name, st.marks);
        }
    }

    fclose(fp);
    fclose(tmp);

    if (found) {
        remove(STUDENT_FILE);
        rename("temp.txt", STUDENT_FILE);
        printf("Record deleted.\n");
    } else {
        remove("temp.txt");
        printf("Roll not found.\n");
    }
}

