#ifndef WORKOUT_H
#define WORKOUT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Workout {
    char gen[10];
    char date[15];
    char exercise_type[30];
    float pace;
    float duration;
    float bwt;
    float cpm;
    float cal;
} Workout;

typedef struct WorkoutNode {
    Workout data;
    struct WorkoutNode *next;
} WorkoutNode;

typedef struct {
    WorkoutNode *front;
    WorkoutNode *rear;
} WorkoutQueue;

void initWorkoutQueue(WorkoutQueue *q);
int isWorkoutQueueEmpty(WorkoutQueue *q);
void enqueueWorkout(WorkoutQueue *q, Workout w);
void dequeueWorkout(WorkoutQueue *q);
void clearWorkoutQueue(WorkoutQueue *q);

void loadWorkoutsFromFile(WorkoutQueue *q, char *unm);
void saveWorkoutsToFile(WorkoutQueue *q, char *unm);

void addWorkout(WorkoutQueue *q, char *unm);
void viewWorkouts(WorkoutQueue *q, char *unm);
void showWorkoutStats(WorkoutQueue *q);
int deleteWorkout(WorkoutQueue *q, char *date, char *type, char *unm);
int editWorkout(WorkoutQueue *q, char *date, char *type, char *unm);
void searchWorkoutByType(WorkoutQueue *q, char *type);
void clearWorkoutMemory(WorkoutQueue *q);
float totalCaloriesBurned(WorkoutQueue *q);
int countWorkouts(WorkoutQueue *q);

#endif
