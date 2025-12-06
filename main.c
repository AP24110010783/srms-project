#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE "students.txt"
#define CREDENTIAL_FILE "credentials.txt"

struct Student {
    char roll[20];
    char name[50];
    float marks;
};

char currentRole[10];
char currentUser[50];

int loginSystem();
void initializeCredentials();
void mainMenu();
void adminMenu();
void staffMenu();
void guestMenu();
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main() {
    initializeCredentials();

    if(loginSystem()) {
        mainMenu();
    } else {
        printf("\nAccess Denied. Exiting...\n");
    }
    return 0;
}

void initializeCredentials() {
    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (!fp) {
        fp = fopen(CREDENTIAL_FILE, "w");
        fprintf(fp, "admin admin123 ADMIN\n");
        fprintf(fp, "staff staff123 STAFF\n");
        fprintf(fp, "guest guest123 GUEST\n");
        fclose(fp);
    } else {
        fclose(fp);
    }
}

int loginSystem() {
    char username[50], password[50];
    char fileUser[50], filePass[50], fileRole[10];

    printf("===== Login =====\n");
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if(!fp) {
        printf("Error: %s not found!\n", CREDENTIAL_FILE);
        return 0;
    }

    while(fscanf(fp, "%s %s %s", fileUser, filePass, fileRole) != EOF) {
        if(strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {
            strcpy(currentRole, fileRole);
            strcpy(currentUser, fileUser);
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void mainMenu() {
    printf("\nWelcome, %s (%s)\n", currentUser, currentRole);
    
    if(strcmp(currentRole, "ADMIN") == 0)
        adminMenu();
    else if(strcmp(currentRole, "STAFF") == 0)
        staffMenu();
    else
        guestMenu();
}

void adminMenu() {
    int choice;
    do {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice){
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }
    } while(1);
}

void staffMenu() {
    int choice;
    do {
        printf("\n===== STAFF MENU =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice){
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }
    } while(1);
}

void guestMenu() {
    int choice;
    do {
        printf("\n===== GUEST MENU =====\n");
        printf("1. Display Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice){
            case 1: displayStudents(); break;
            case 2: searchStudent(); break;
            case 3: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }
    } while(1);
}

void addStudent() {
    struct Student st;
    FILE *fp = fopen(STUDENT_FILE, "a");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Roll No (Alphanumeric): ");
    scanf("%s", st.roll);
    printf("Enter Name: ");
    scanf("%s", st.name);
    printf("Enter Marks: ");
    scanf("%f", &st.marks);

    fprintf(fp, "%s %s %.2f\n", st.roll, st.name, st.marks);
    fclose(fp);
    printf("Student added successfully!\n");
}

void displayStudents() {
    struct Student st;
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("\nNo data found or file missing.\n");
        return;
    }

    printf("\n%-15s %-20s %-10s\n", "ROLL NO", "NAME", "MARKS");
    printf("---------------------------------------------\n");
    while(fscanf(fp, "%s %s %f", st.roll, st.name, &st.marks) != EOF) {
        printf("%-15s %-20s %-10.2f\n", st.roll, st.name, st.marks);
    }
    fclose(fp);
}

void searchStudent() {
    struct Student st;
    char searchRoll[20];
    int found = 0;

    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("\nNo data found.\n");
        return;
    }

    printf("\nEnter Roll No to search: ");
    scanf("%s", searchRoll);

    while(fscanf(fp, "%s %s %f", st.roll, st.name, &st.marks) != EOF) {
        if(strcmp(st.roll, searchRoll) == 0) {
            printf("\nStudent Found:\n");
            printf("Roll: %s\nName: %s\nMarks: %.2f\n", st.roll, st.name, st.marks);
            found = 1;
            break;
        }
    }
    if(!found) printf("Student not found!\n");
    fclose(fp);
}

void updateStudent() {
    struct Student st;
    char updateRoll[20];
    int found = 0;

    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("\nNo data found.\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        fclose(fp);
        printf("Error creating temp file.\n");
        return;
    }

    printf("\nEnter Roll No to update: ");
    scanf("%s", updateRoll);

    while(fscanf(fp, "%s %s %f", st.roll, st.name, &st.marks) != EOF) {
        if(strcmp(st.roll, updateRoll) == 0) {
            found = 1;
            printf("Current Data: %s %s %.2f\n", st.roll, st.name, st.marks);
            printf("Enter New Name: ");
            scanf("%s", st.name);
            printf("Enter New Marks: ");
            scanf("%f", &st.marks);
        }
        fprintf(temp, "%s %s %.2f\n", st.roll, st.name, st.marks);
    }
    
    fclose(fp);
    fclose(temp);

    if(found) {
        remove(STUDENT_FILE);
        rename("temp.txt", STUDENT_FILE);
        printf("Student updated successfully.\n");
    } else {
        remove("temp.txt");
        printf("Student not found.\n");
    }
}

void deleteStudent() {
    struct Student st;
    char deleteRoll[20];
    int found = 0;

    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("\nNo data found.\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        fclose(fp);
        printf("Error creating temp file.\n");
        return;
    }

    printf("\nEnter Roll No to delete: ");
    scanf("%s", deleteRoll);

    while(fscanf(fp, "%s %s %f", st.roll, st.name, &st.marks) != EOF) {
        if(strcmp(st.roll, deleteRoll) == 0) {
            found = 1;
            printf("Student %s deleted.\n", st.name);
            continue; 
        }
        fprintf(temp, "%s %s %.2f\n", st.roll, st.name, st.marks);
    }

    fclose(fp);
    fclose(temp);

    if(found) {
        remove(STUDENT_FILE);
        rename("temp.txt", STUDENT_FILE);
    } else {
        remove("temp.txt");
        printf("Student not found.\n");
    }
}