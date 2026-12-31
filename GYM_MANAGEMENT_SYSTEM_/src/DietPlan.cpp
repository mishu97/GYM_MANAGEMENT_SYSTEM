#include "DietPlan.h"

DietPlan::DietPlan() {
    dietPlanID = "";
    memberID = "";
    planName = "";
    goal = "";
    durationDays = 0;
    dailyCalorieTarget = 0.0;
    startDate = "";
    endDate = "";
    status = "Active";
}

DietPlan::DietPlan(string dietPlanID, string memberID, string planName, string goal,
                   int durationDays, double dailyCalorieTarget, string startDate, string endDate,
                   string status) {
    this->dietPlanID = dietPlanID;
    this->memberID = memberID;
    this->planName = planName;
    this->goal = goal;
    this->durationDays = durationDays;
    this->dailyCalorieTarget = dailyCalorieTarget;
    this->startDate = startDate;
    this->endDate = endDate;
    this->status = status;
}

string DietPlan::getDietPlanID() const {
    return dietPlanID;
}

string DietPlan::getMemberID() const {
    return memberID;
}

string DietPlan::getPlanName() const {
    return planName;
}

string DietPlan::getGoal() const {
    return goal;
}

int DietPlan::getDurationDays() const {
    return durationDays;
}

double DietPlan::getDailyCalorieTarget() const {
    return dailyCalorieTarget;
}

string DietPlan::getStartDate() const {
    return startDate;
}

string DietPlan::getEndDate() const {
    return endDate;
}

string DietPlan::getStatus() const {
    return status;
}

void DietPlan::setPlanName(const string& name) {
    planName = name;
}

void DietPlan::setGoal(const string& goal) {
    this->goal = goal;
}

void DietPlan::setDurationDays(int days) {
    durationDays = days;
}

void DietPlan::setDailyCalorieTarget(double calories) {
    dailyCalorieTarget = calories;
}

void DietPlan::setStartDate(const string& date) {
    startDate = date;
}

void DietPlan::setEndDate(const string& date) {
    endDate = date;
}

void DietPlan::setStatus(const string& status) {
    this->status = status;
}

string DietPlan::toFileString() const {
    return dietPlanID + "|" + memberID + "|" + planName + "|" + goal + "|" +
           to_string(durationDays) + "|" + to_string(dailyCalorieTarget) + "|" + startDate + "|" +
           endDate + "|" + status;
}