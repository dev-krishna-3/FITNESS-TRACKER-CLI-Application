#ifndef GOAL_H
#define GOAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "WORKOUT.h"   

#define MAX_DESC 100    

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

void pushGoal(GoalNode **top, const char *desc, const char *category, const char *dueDate);
void updateGoal(GoalNode *top, const char *newDesc, const char *newCategory, const char *newDueDate);
void completeGoal(GoalNode *top);
void popGoal(GoalNode **top);
void displayGoals(GoalNode *top);
void clearGoals(GoalNode **top);

void updateGoalProgress(GoalNode *top, WorkoutQueue *q, float targetCalories);

#endif 
