#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "goal.h"
#include "workout.c"  

typedef struct GoalNode {
    char description[MAX_DESC];
    char category[20];
    char dueDate[15];
    int completed;
    float progress;
    float targetCalories;  
    float targetDeficit;   
    struct GoalNode *next;
} GoalNode;


void pushGoal(GoalNode **top, const char *desc, const char *category, const char *dueDate) {
    GoalNode *newGoal = (GoalNode *)malloc(sizeof(GoalNode));
    if (!newGoal) {
        printf("Memory allocation failed!\n");
        return;
    }
    strncpy(newGoal->description, desc, MAX_DESC - 1);
    newGoal->description[MAX_DESC - 1] = '\0';
    strncpy(newGoal->category, category, 19);
    newGoal->category[19] = '\0';
    strncpy(newGoal->dueDate, dueDate, 14);
    newGoal->dueDate[14] = '\0';
    newGoal->completed = 0;
    newGoal->progress = 0.0f;
    newGoal->next = *top;
    *top = newGoal;
    printf("Goal set: %s [%s] due by %s\n", desc, category, dueDate);
}

void updateGoal(GoalNode *top, const char *newDesc, const char *newCategory, const char *newDueDate) {
    if (!top) {
        printf("No goals to update.\n");
        return;
    }
    if (newDesc) strncpy(top->description, newDesc, MAX_DESC - 1);
    if (newCategory) strncpy(top->category, newCategory, 19);
    if (newDueDate) strncpy(top->dueDate, newDueDate, 14);
    top->description[MAX_DESC - 1] = '\0';
    top->category[19] = '\0';
    top->dueDate[14] = '\0';
    printf("Latest goal updated to: %s [%s] due by %s\n", top->description, top->category, top->dueDate);
}

void completeGoal(GoalNode *top) {
    if (!top) {
        printf("No goals to complete.\n");
        return;
    }
    top->completed = 1;
    top->progress = 100.0f;
    printf("Goal completed: %s\n", top->description);
}

void popGoal(GoalNode **top) {
    if (!*top) {
        printf("No goals to remove.\n");
        return;
    }
    GoalNode *temp = *top;
    *top = (*top)->next;
    printf("Removed goal: %s\n", temp->description);
    free(temp);
}

void displayGoals(GoalNode *top) {
    if (!top) {
        printf("No goals set.\n");
        return;
    }
    printf("\nCurrent Goals:\n");
    GoalNode *current = top;
    int count = 1;
    while (current) {
        printf("%d. %s [%s] Due: %s | Status: %s | Progress: %.2f%%\n",
               count++, current->description, current->category, current->dueDate,
               current->completed ? "Completed" : "Pending",
               current->progress);
        current = current->next;
    }
}

void updateGoalProgress(GoalNode *top, WorkoutQueue *q, float targetCalories) {
    if (!top || !q) return;
    float totalCalories = 0;
    WorkoutNode *curr = q->front;
    while (curr) {
        totalCalories += curr->data.cal;
        curr = curr->next;
    }
    top->progress = (totalCalories / targetCalories) * 100.0f;
    if (top->progress > 100.0f) top->progress = 100.0f;
    if (top->progress == 100.0f) top->completed = 1;
}

void clearGoals(GoalNode **top) {
    while (*top)
        popGoal(top);
}
