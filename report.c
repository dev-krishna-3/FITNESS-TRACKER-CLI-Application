#include "report.h"
#include <time.h>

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

void getCurrentDate(char *dateStr) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(dateStr, 15, "%d/%m/%Y", t);
}

void getDateDaysAgo(char *dateStr, int daysAgo) {
    time_t now = time(NULL);
    now -= (daysAgo * 24 * 60 * 60);
    struct tm *t = localtime(&now);
    strftime(dateStr, 15, "%d/%m/%Y", t);
}

time_t dateStringToTime(const char *dateStr) {
    struct tm tm = {0};
    int day, month, year;
    if (sscanf(dateStr, "%d/%d/%d", &day, &month, &year) != 3) return -1;
    tm.tm_mday = day;
    tm.tm_mon = month - 1; 
    tm.tm_year = year - 1900;
    return mktime(&tm);
}

int compareDates(const char *date1, const char *date2) {
    time_t t1 = dateStringToTime(date1);
    time_t t2 = dateStringToTime(date2);
    if (t1 == -1 || t2 == -1) return 0;
    if (t1 < t2) return -1;
    if (t1 > t2) return 1;
    return 0;
}

int isDateInRange(const char *workoutDate, const char *startDate, const char *endDate) {
    if (!workoutDate || !startDate || !endDate) return 0;
    return (compareDates(workoutDate, startDate) >= 0 && compareDates(workoutDate, endDate) <= 0);
}

ExerciseFreq* buildExerciseFrequencyList(WorkoutQueue *q, const char *startDate, const char *endDate) {
    if (!q || !q->front) return NULL;
    ExerciseFreq *freqList = NULL;
    WorkoutNode *current = q->front;

    while (current) {
        if (isDateInRange(current->data.date, startDate, endDate)) {
            ExerciseFreq *freq = freqList;
            int found = 0;
            while (freq) {
                if (strcmp(freq->exerciseType, current->data.exercise_type) == 0) {
                    freq->count++;
                    freq->totalDuration += current->data.duration;
                    freq->totalCalories += current->data.cal;
                    found = 1;
                    break;
                }
                freq = freq->next;
            }
            if (!found) {
                ExerciseFreq *newFreq = (ExerciseFreq*)malloc(sizeof(ExerciseFreq));
                if (newFreq) {
                    strcpy(newFreq->exerciseType, current->data.exercise_type);
                    newFreq->count = 1;
                    newFreq->totalDuration = current->data.duration;
                    newFreq->totalCalories = current->data.cal;
                    newFreq->next = freqList;
                    freqList = newFreq;
                }
            }
        }
        current = current->next;
    }
    return freqList;
}

void findMostFrequentExercise(ExerciseFreq *freqList, char *mostFrequent, int *maxCount) {
    if (!freqList) {
        strcpy(mostFrequent, "None");
        *maxCount = 0;
        return;
    }
    strcpy(mostFrequent, freqList->exerciseType);
    *maxCount = freqList->count;
    ExerciseFreq *current = freqList->next;
    while (current) {
        if (current->count > *maxCount) {
            strcpy(mostFrequent, current->exerciseType);
            *maxCount = current->count;
        }
        current = current->next;
    }
}

void freeExerciseFreqList(ExerciseFreq *freqList) {
    while (freqList) {
        ExerciseFreq *temp = freqList;
        freqList = freqList->next;
        free(temp);
    }
}

ReportSummary calculateReportStats(WorkoutQueue *q, char *username, const char *startDate, const char *endDate) {
    ReportSummary report = {0};
    strcpy(report.username, username);
    snprintf(report.dateRange, sizeof(report.dateRange), "%s to %s", startDate, endDate);

    if (!q || !q->front) {
        strcpy(report.mostFrequentExercise, "No workouts found");
        return report;
    }

    float totalDuration = 0;
    WorkoutNode *current = q->front;   // ✅ added missing declaration
    while (current) {
        if (isDateInRange(current->data.date, startDate, endDate)) {
            report.totalWorkouts++;
            report.totalCalories += current->data.cal;
            totalDuration += current->data.duration;
        }
        current = current->next;
    }

    if (report.totalWorkouts > 0)
        report.averageDuration = totalDuration / report.totalWorkouts;

    ExerciseFreq *freqList = buildExerciseFrequencyList(q, startDate, endDate);
    findMostFrequentExercise(freqList, report.mostFrequentExercise, &report.mostFrequentCount);
    freeExerciseFreqList(freqList);

    return report;
}