#ifndef DIET_PLAN_MANAGER_H
#define DIET_PLAN_MANAGER_H

class DietPlanManager {
   public:
    // Basic Diet Plan Features
    void createDietPlan();
    void viewAllDietPlans() const;
    void searchDietPlanByID() const;
    void updateDietPlan();
    void deleteDietPlan();
    void searchDietPlanByMemberID() const;
    void assignDietPlanToMember();

    // Advanced Diet Plan Features
    void addMealToDietPlan();
    void dailyMealSchedule() const;
    void weeklyDietPlan() const;
    void monthlyNutritionReport() const;
    void calorieTracking() const;
    void updateMealCompletionStatus();
    void memberWiseNutritionProgress() const;
    void updateDietPlanStatus();
};

#endif