typedef struct User {
    char email[64];
    char username[32];
    char password[128];
    char gender[8]; // Male/Female

    struct GoalNode *topGoal;
    struct WorkoutQueue *workouts;
    struct DietLog *diet;
    struct Notification *notifications;
    struct User *next;
} User;
