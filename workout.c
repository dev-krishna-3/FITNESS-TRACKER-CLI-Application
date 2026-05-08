#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "activity.h"

typedef struct Workout {
    char gen[10];
    char date[15];
    char exercise_type[30];
    float pace, duration, bwt, cpm, cal;
} Workout;

typedef struct WorkoutNode {
    Workout data;
    struct WorkoutNode *next;
} WorkoutNode;

typedef struct {
    WorkoutNode *front;
    WorkoutNode *rear;
} WorkoutQueue;

void initWorkoutQueue(WorkoutQueue *q) {
    q->front = q->rear = NULL;
}

int isWorkoutQueueEmpty(WorkoutQueue *q) {
    return q->front == NULL;
}

void enqueueWorkout(WorkoutQueue *q, Workout w) {
    WorkoutNode *newNode = (WorkoutNode*)malloc(sizeof(WorkoutNode));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        return;
    }
    newNode->data = w;
    newNode->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

void dequeueWorkout(WorkoutQueue *q) {
    if (isWorkoutQueueEmpty(q)) {
        printf("No workouts found.\n");
        return;
    }
    WorkoutNode *temp = q->front;
    q->front = q->front->next;
    free(temp);
    if (q->front == NULL)
        q->rear = NULL;
}

void clearWorkoutQueue(WorkoutQueue *q) {
    while (!isWorkoutQueueEmpty(q))
        dequeueWorkout(q);
}

void loadWorkoutsFromFile(WorkoutQueue *q, char *unm) {
    char filenm[100];
    sprintf(filenm, "%s.txt", unm);
    FILE *fp = fopen(filenm, "r");
    if (!fp) {
        printf("No previous workouts found for %s. Creating new file...\n", unm);
        fp = fopen(filenm, "w");
        if (fp) fclose(fp);
        return;
    }

    Workout w;
    while (fscanf(fp, "%s %s %s %f %f %f %f %f",
                  w.gen, w.date, w.exercise_type,
                  &w.pace, &w.duration, &w.bwt, &w.cpm, &w.cal) != EOF) {
        enqueueWorkout(q, w);
    }
    fclose(fp);
}

void saveWorkoutsToFile(WorkoutQueue *q, char *unm) {
    char filenm[100];
    sprintf(filenm, "%s.txt", unm);
    FILE *fp = fopen(filenm, "w");
    if (!fp) {
        printf("Error opening file for writing!\n");
        return;
    }

    WorkoutNode *temp = q->front;
    while (temp) {
        Workout w = temp->data;
        fprintf(fp, "%s %s %s %.2f %.2f %.2f %.2f %.2f\n",
                w.gen, w.date, w.exercise_type,
                w.pace, w.duration, w.bwt, w.cpm, w.cal);
        temp = temp->next;
    }
    fclose(fp);
}

void addWorkout(WorkoutQueue *q, char *unm) {
    Workout w;
    char filenm[100];
    sprintf(filenm, "%s.txt", unm);
    FILE *fp = fopen(filenm, "a");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter your Gender: ");
    scanf("%s", w.gen);
    printf("Enter the Date (DD/MM/YYYY): ");
    scanf("%s", w.date);
    printf("Enter Exercise Type: ");
    scanf("%s", w.exercise_type);
    printf("Enter Exercise Pace (km/hr): ");
    scanf("%f", &w.pace);
    printf("Enter Duration (min): ");
    scanf("%f", &w.duration);
    printf("Enter Bodyweight (kg): ");
    scanf("%f", &w.bwt);

    w.cpm = (w.pace * 3.5 * w.bwt) / 200;
    w.cal = w.cpm * w.duration;

    fprintf(fp, "%s %s %s %.2f %.2f %.2f %.2f %.2f\n",
            w.gen, w.date, w.exercise_type,
            w.pace, w.duration, w.bwt, w.cpm, w.cal);
    fclose(fp);

    enqueueWorkout(q, w);
    printf("\nWorkout added successfully and saved to %s!\n", filenm);
}

void viewWorkouts(WorkoutQueue *q, char *unm) {
    if (isWorkoutQueueEmpty(q)) {
        printf("No workouts available.\n");
        return;
    }

    printf("\n--------- All Workouts for %s ---------\n", unm);
    WorkoutNode *curr = q->front;
    while (curr) {
        Workout w = curr->data;
        printf("Date: %s | Type: %s | Duration: %.2f min | Calories: %.2f\n",
               w.date, w.exercise_type, w.duration, w.cal);
        curr = curr->next;
    }
}

void showWorkoutStats(WorkoutQueue *q) {
    if (isWorkoutQueueEmpty(q)) {
        printf("No workouts available to show stats.\n");
        return;
    }

    int count = 0;
    float totalCal = 0, totalDuration = 0;
    WorkoutNode *curr = q->front;

    while (curr) {
        totalCal += curr->data.cal;
        totalDuration += curr->data.duration;
        count++;
        curr = curr->next;
    }

    printf("\n---- Workout Summary ----\n");
    printf("Total Workouts: %d\n", count);
    printf("Total Calories Burned: %.2f\n", totalCal);
    printf("Average Duration: %.2f min\n", (count ? totalDuration / count : 0));
}

int deleteWorkout(WorkoutQueue *q, char *date, char *type, char *unm) {
    WorkoutNode *curr = q->front, *prev = NULL;
    while (curr) {
        if (strcmp(curr->data.date, date) == 0 && strcmp(curr->data.exercise_type, type) == 0) {
            if (prev)
                prev->next = curr->next;
            else
                q->front = curr->next;
            if (curr == q->rear)
                q->rear = prev;
            free(curr);
            saveWorkoutsToFile(q, unm);
            printf("Workout deleted successfully.\n");
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }
    printf("Workout not found.\n");
    return 0;
}

int editWorkout(WorkoutQueue *q, char *date, char *type, char *unm) {
    WorkoutNode *curr = q->front;
    while (curr) {
        if (strcmp(curr->data.date, date) == 0 && strcmp(curr->data.exercise_type, type) == 0) {
            printf("Editing Workout: %s %s\n", date, type);
            printf("Enter New Pace (km/hr): ");
            scanf("%f", &curr->data.pace);
            printf("Enter New Duration (min): ");
            scanf("%f", &curr->data.duration);
            printf("Enter New Bodyweight (kg): ");
            scanf("%f", &curr->data.bwt);
            curr->data.cpm = (curr->data.pace * 3.5 * curr->data.bwt) / 200;
            curr->data.cal = curr->data.cpm * curr->data.duration;
            saveWorkoutsToFile(q, unm);
            printf("Workout updated successfully.\n");
            return 1;
        }
        curr = curr->next;
    }
    printf("Workout not found.\n");
    return 0;
}

void searchWorkoutByType(WorkoutQueue *q, char *type) {
    WorkoutNode *curr = q->front;
    int found = 0;
    while (curr) {
        if (strcmp(curr->data.exercise_type, type) == 0) {
            printf("Date: %s | Duration: %.2f min | Calories: %.2f\n",
                   curr->data.date, curr->data.duration, curr->data.cal);
            found = 1;
        }
        curr = curr->next;
    }
    if (!found)
        printf("No workouts found for type '%s'.\n", type);
}

void clearWorkoutMemory(WorkoutQueue *q) {
    clearWorkoutQueue(q);
}

float totalCaloriesBurned(WorkoutQueue *q) {
    float total = 0;
    WorkoutNode *curr = q->front;
    while (curr) {
        total += curr->data.cal;
        curr = curr->next;
    }
    return total;
}

int countWorkouts(WorkoutQueue *q) {
    int count = 0;
    WorkoutNode *curr = q->front;
    while (curr) {
        count++;
        curr = curr->next;
    }
    return count;
}
