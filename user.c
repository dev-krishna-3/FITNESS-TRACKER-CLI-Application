#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct User {
    char email[30];
    char username[30];
    char password[25];
    
    struct User *next;

    struct GoalNode *topGoal;       
    struct Notification *notifications;  
    struct DietLog *diet;         
} User;



User *head = NULL; 

void loadUsersFromFile() {
    FILE *fp = fopen("User.txt", "r");
    if (fp == NULL) return;

    User *newUser;
    char email[30], username[30], password[25];

    while (fscanf(fp, "%s\n%s\n%s\n", email, username, password) != EOF) {
        newUser = (User *)malloc(sizeof(User));
        strcpy(newUser->email, email);
        strcpy(newUser->username, username);
        strcpy(newUser->password, password);
        newUser->next = head;
        head = newUser;
    }
    fclose(fp);
}

void saveUsersToFile() {
    FILE *fp = fopen("User.txt", "w");
    if (fp == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    User *temp = head;
    while (temp != NULL) {
        fprintf(fp, "%s\n%s\n%s\n", temp->email, temp->username, temp->password);
        temp = temp->next;
    }
    fclose(fp);
}

int registerUser() {
    char email[30], username[30], password[25];
    printf("Enter Your E-mail: ");
    scanf("%s", email);
    printf("Enter Your Username: ");
    scanf("%s", username);
    printf("Enter Your Password: ");
    scanf("%s", password);

    // Check for duplicates
    User *temp = head;
    while (temp != NULL) {
        if (strcmp(temp->email, email) == 0 || strcmp(temp->username, username) == 0) {
            printf("User already exists with this email or username. Registration failed.\n");
            return 0;
        }
        temp = temp->next;
    }

    // Create new user node
    User *newUser = (User *)malloc(sizeof(User));
    strcpy(newUser->email, email);
    strcpy(newUser->username, username);
    strcpy(newUser->password, password);
    newUser->next = head;
    head = newUser;

    saveUsersToFile();
    printf("User Registered Successfully.\n");
    return 1;
}

int loginUser(char *loggedInUsername) {
    char username[30], password[25];
    printf("Enter Username: ");
    scanf("%s", username);
    printf("Enter Password: ");
    scanf("%s", password);

    User *temp = head;
    while (temp != NULL) {
        if (strcmp(temp->username, username) == 0 && strcmp(temp->password, password) == 0) {
            strcpy(loggedInUsername, temp->username);
            printf("Login successful! Welcome %s\n", loggedInUsername);
            return 1;
        }
        temp = temp->next;
    }

    printf("Invalid username or password.\n");
    return 0;
}

int changePassword(const char *loggedInUsername) {
    char oldPassword[25], newPassword[25];
    User *temp = head;

    while (temp != NULL) {
        if (strcmp(temp->username, loggedInUsername) == 0) {
            printf("Enter Old Password: ");
            scanf("%s", oldPassword);

            if (strcmp(temp->password, oldPassword) != 0) {
                printf("Incorrect old password.\n");
                return 0;
            }

            printf("Enter New Password: ");
            scanf("%s", newPassword);
            strcpy(temp->password, newPassword);
            saveUsersToFile();
            printf("Password changed successfully.\n");
            return 1;
        }
        temp = temp->next;
    }

    printf("User not found.\n");
    return 0;
}

void freeUserList() {
    User *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}
