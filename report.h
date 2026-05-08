#ifndef REPORT_H
#define REPORT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct WorkoutNode WorkoutNode;
typedef struct WorkoutQueue WorkoutQueue;
typedef struct Workout Workout;

typedef struct ReportSummary {
    int totalWorkouts;
    float totalCalories;
    float averageDuration;
    char mostFrequentExercise[30];
    int mostFrequentCount;
    char dateRange[50];
    char username[32];
} ReportSummary;

typedef struct ExerciseFreq {
    char exerciseType[30];
    int count;
    float totalDuration;
    float totalCalories;
    struct ExerciseFreq *next;
} ExerciseFreq;

void generateWeeklyReport(WorkoutQueue *q, char *username);
void generateMonthlyReport(WorkoutQueue *q, char *username);
void displayReport(char *username);

int isDateInRange(const char *workoutDate, const char *startDate, const char *endDate);
void getCurrentDate(char *dateStr);
void getDateDaysAgo(char *dateStr, int daysAgo);
int compareDates(const char *date1, const char *date2);
ReportSummary calculateReportStats(WorkoutQueue *q, char *username, const char *startDate, const char *endDate);
void printFormattedReport(ReportSummary *report, const char *reportType);
ExerciseFreq* buildExerciseFrequencyList(WorkoutQueue *q, const char *startDate, const char *endDate);
void findMostFrequentExercise(ExerciseFreq *freqList, char *mostFrequent, int *maxCount);
void freeExerciseFreqList(ExerciseFreq *freqList);
void freeReportSummary(ReportSummary *report);

#endif
