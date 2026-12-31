
#ifndef WORKOUT_SCHEDULE_H
#define WORKOUT_SCHEDULE_H

#include <string>
using namespace std;

class WorkoutSchedule {
   private:
    string scheduleID;
    string memberID;
    string trainerID;
    string workoutName;
    string workoutType;
    string workoutDate;
    string startTime;
    string endTime;
    string instructions;
    string completionStatus;

   public:
    WorkoutSchedule();

    WorkoutSchedule(string scheduleID, string memberID, string trainerID, string workoutName,
                    string workoutType, string workoutDate, string startTime, string endTime,
                    string instructions, string completionStatus = "Pending");

    string getScheduleID() const;
    string getMemberID() const;
    string getTrainerID() const;
    string getWorkoutName() const;
    string getWorkoutType() const;
    string getWorkoutDate() const;
    string getStartTime() const;
    string getEndTime() const;
    string getInstructions() const;
    string getCompletionStatus() const;

    void setCompletionStatus(const string& status);

    string toFileString() const;
};

#endif
