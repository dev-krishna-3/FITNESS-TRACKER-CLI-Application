#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "workout.h"
#include "goal.h"
#include "report.h"
#include "user.h"

#define ADMIN_USERNAME "admin"
#define ADMIN_PASSWORD "fitlife123"

void logEvent(const char *event) {
    FILE *fp = fopen("logs/system_log.txt", "a");
    if (!fp) return;
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char timestamp[50];
    strftime(timestamp, sizeof(timestamp), "%d/%m/%Y %H:%M:%S", t);
    fprintf(fp, "[%s] %s\n", timestamp, event);
    fclose(fp);
}

void listAllUsers() {
    FILE *fp = fopen("User.txt", "r");
    if (!fp) { 
        printf("No users found.\n"); 
        return; 
    }

    char email[50], uname[30], pass[25];
    int count = 0;
    printf("\n===== REGISTERED USERS =====\n");
    while (fscanf(fp, "%s %s %s", email, uname, pass) == 3)
        printf("%d. %s (%s)\n", ++count, uname, email);
    fclose(fp);
    if (count == 0) printf("No users registered.\n");
}

void deleteUserFromSystem(const char *username) {
    FILE *fp = fopen("User.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!fp || !temp) { 
        printf("Error accessing user file.\n"); 
        return; 
    }

    char email[50], uname[30], pass[25];
    int found = 0;
    while (fscanf(fp, "%s %s %s", email, uname, pass) == 3) {
        if (strcmp(uname, username) != 0)
            fprintf(temp, "%s %s %s\n", email, uname, pass);
        else found = 1;
    }

    fclose(fp);
    fclose(temp);
    remove("User.txt");
    rename("temp.txt", "User.txt");

    if (found) printf("User '%s' deleted successfully.\n", username);
    else printf("User '%s' not found.\n", username);
}

int main() {
    int choice, subChoice;
    char loggedInUser[30] = "";
    int loggedIn = 0;

    loadUsersFromFile();
    mkdir("logs", 0700);

    printf("===============================================\n");
    printf("     FITLIFE WELLNESS MANAGEMENT SYSTEM     \n");
    printf("===============================================\n");

    while (1) {
        printf("\n==== MAIN MENU ====\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerUser();
                break;

            case 2: {
                char uname[30], pass[30];
                printf("Username: "); scanf("%s", uname);
                printf("Password: "); scanf("%s", pass);

                if (strcmp(uname, ADMIN_USERNAME) == 0 && strcmp(pass, ADMIN_PASSWORD) == 0) {
                    printf("\nAdmin login successful.\n");
                    logEvent("Admin logged in");
                    int adminChoice;
                    while (1) {
                        printf("\n===== ADMIN DASHBOARD =====\n");
                        printf("1. View All Users\n");
                        printf("2. Delete User\n");
                        printf("3. View Logs\n");
                        printf("4. Logout\n");
                        printf("Enter choice: ");
                        scanf("%d", &adminChoice);

                        if (adminChoice == 1)
                            listAllUsers();
                        else if (adminChoice == 2) {
                            char unameDel[30];
                            printf("Enter username to delete: ");
                            scanf("%s", unameDel);
                            deleteUserFromSystem(unameDel);
                        }
                        else if (adminChoice == 3) {
                            FILE *fp = fopen("logs/system_log.txt", "r");
                            if (!fp) { printf("No logs found.\n"); continue; }
                            char line[256];
                            printf("\n===== SYSTEM LOGS =====\n");
                            while (fgets(line, sizeof(line), fp))
                                printf("%s", line);
                            fclose(fp);
                        }
                        else if (adminChoice == 4) {
                            printf("Admin logged out.\n");
                            logEvent("Admin logged out");
                            break;
                        } else printf("Invalid option.\n");
                    }
                } 
                else if (loginUser(uname, pass)) {
                    strcpy(loggedInUser, uname);
                    loggedIn = 1;
                    printf("User login successful.\n");
                    char logMsg[100];
                    sprintf(logMsg, "User '%s' logged in", loggedInUser);
                    logEvent(logMsg);

                    WorkoutQueue workoutQ;
                    initWorkoutQueue(&workoutQ);
                    loadWorkoutsFromFile(&workoutQ, loggedInUser);

                    GoalNode *goalStack = NULL;

                    while (loggedIn) {
                        printf("\n==== USER DASHBOARD (%s) ====\n", loggedInUser);
                        printf("1. Add Workout\n");
                        printf("2. View Workouts\n");
                        printf("3. Workout Stats\n");
                        printf("4. Set Goal\n");
                        printf("5. View Goals\n");
                        printf("6. Weekly Report\n");
                        printf("7. Monthly Report\n");
                        printf("8. Change Password\n");
                        printf("9. Logout\n");
                        printf("Enter your choice: ");
                        scanf("%d", &subChoice);

                        if (subChoice == 9) {
                            sprintf(logMsg, "User '%s' logged out", loggedInUser);
                            logEvent(logMsg);
                            loggedIn = 0;
                            printf("Logged out successfully.\n");
                            break;
                        }

                        switch (subChoice) {
                            case 1: addWorkout(&workoutQ, loggedInUser); break;
                            case 2: viewWorkouts(&workoutQ, loggedInUser); break;
                            case 3: showWorkoutStats(&workoutQ); break;
                            case 4: {
                                char desc[100], cat[20], due[15];
                                printf("Enter Goal Description: "); scanf(" %[^\n]", desc);
                                printf("Enter Category: "); scanf("%s", cat);
                                printf("Enter Due Date (DD/MM/YYYY): "); scanf("%s", due);
                                pushGoal(&goalStack, desc, cat, due);
                                break;
                            }
                            case 5: displayGoals(goalStack); break;
                            case 6: generateWeeklyReport(&workoutQ, loggedInUser); break;
                            case 7: generateMonthlyReport(&workoutQ, loggedInUser); break;
                            case 8: changePassword(loggedInUser); break;
                            default: printf("Invalid option.\n");
                        }
                    }
                } else {
                    printf("Invalid username or password.\n");
                }
                break;
            }

            case 3:
                printf("Exiting program...\n");
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }
}