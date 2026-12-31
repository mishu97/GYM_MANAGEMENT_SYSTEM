
#include "WorkoutSchedule.h"

WorkoutSchedule::WorkoutSchedule() {
    scheduleID = "";
    memberID = "";
    trainerID = "";
    workoutName = "";
    workoutType = "";
    workoutDate = "";
    startTime = "";
    endTime = "";
    instructions = "";
    completionStatus = "Pending";
}

WorkoutSchedule::WorkoutSchedule(string scheduleID, string memberID, string trainerID,
                                 string workoutName, string workoutType, string workoutDate,
                                 string startTime, string endTime, string instructions,
                                 string completionStatus) {
    this->scheduleID = scheduleID;
    this->memberID = memberID;
    this->trainerID = trainerID;
    this->workoutName = workoutName;
    this->workoutType = workoutType;
    this->workoutDate = workoutDate;
    this->startTime = startTime;
    this->endTime = endTime;
    this->instructions = instructions;
    this->completionStatus = completionStatus;
}

string WorkoutSchedule::getScheduleID() const {
    return scheduleID;
}

string WorkoutSchedule::getMemberID() const {
    return memberID;
}

string WorkoutSchedule::getTrainerID() const {
    return trainerID;
}

string WorkoutSchedule::getWorkoutName() const {
    return workoutName;
}

string WorkoutSchedule::getWorkoutType() const {
    return workoutType;
}

string WorkoutSchedule::getWorkoutDate() const {
    return workoutDate;
}

string WorkoutSchedule::getStartTime() const {
    return startTime;
}

string WorkoutSchedule::getEndTime() const {
    return endTime;
}

string WorkoutSchedule::getInstructions() const {
    return instructions;
}

string WorkoutSchedule::getCompletionStatus() const {
    return completionStatus;
}

void WorkoutSchedule::setCompletionStatus(const string& status) {
    completionStatus = status;
}

string WorkoutSchedule::toFileString() const {
    return scheduleID + "|" + memberID + "|" + trainerID + "|" + workoutName + "|" + workoutType +
           "|" + workoutDate + "|" + startTime + "|" + endTime + "|" + instructions + "|" +
           completionStatus;
}
