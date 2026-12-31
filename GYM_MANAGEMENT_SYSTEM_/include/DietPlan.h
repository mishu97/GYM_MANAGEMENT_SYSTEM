#ifndef DIET_PLAN_H
#define DIET_PLAN_H

#include <string>
using namespace std;

class DietPlan {
   private:
    string dietPlanID;
    string memberID;
    string planName;
    string goal;
    int durationDays;
    double dailyCalorieTarget;
    string startDate;
    string endDate;
    string status;

   public:
    DietPlan();

    DietPlan(string dietPlanID, string memberID, string planName, string goal, int durationDays,
             double dailyCalorieTarget, string startDate, string endDate, string status = "Active");

    string getDietPlanID() const;
    string getMemberID() const;
    string getPlanName() const;
    string getGoal() const;
    int getDurationDays() const;
    double getDailyCalorieTarget() const;
    string getStartDate() const;
    string getEndDate() const;
    string getStatus() const;

    void setPlanName(const string& name);
    void setGoal(const string& goal);
    void setDurationDays(int days);
    void setDailyCalorieTarget(double calories);
    void setStartDate(const string& date);
    void setEndDate(const string& date);
    void setStatus(const string& status);

    string toFileString() const;
};

#endif