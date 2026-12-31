
#ifndef WORKOUT_SCHEDULE_MANAGER_H
#define WORKOUT_SCHEDULE_MANAGER_H

class WorkoutScheduleManager {
   public:
    // Basic Workout Schedule Features
    void createWorkoutSchedule();
    void viewAllWorkoutSchedules() const;
    void searchScheduleByMemberID() const;
    void searchScheduleByTrainerID() const;
    void updateWorkoutSchedule();
    void deleteWorkoutSchedule();
    void viewMemberWorkoutPlan() const;

    // Advanced Workout Schedule Features
    void dailyWorkoutSchedule() const;
    void weeklyWorkoutPlan() const;
    void monthlyWorkoutReport() const;
    void trainerWiseScheduleReport() const;
    void memberWiseWorkoutProgress() const;
    void checkScheduleConflict() const;
    void updateWorkoutCompletionStatus();
};

#endif
