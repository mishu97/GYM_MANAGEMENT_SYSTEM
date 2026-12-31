#ifndef SEARCH_INFORMATION_MANAGER_H
#define SEARCH_INFORMATION_MANAGER_H

#include <string>

using namespace std;

class SearchInformationManager {
   public:
    // Individual Information Search
    void searchMemberInformation() const;
    void searchTrainerInformation() const;
    void searchMembershipInformation() const;
    void searchAttendanceInformation() const;
    void searchPaymentInformation() const;
    void searchWorkoutScheduleInformation() const;
    void searchEquipmentInformation() const;
    void searchDietPlanInformation() const;
    void searchMealInformation() const;
    void searchNutritionProgress() const;

    // General Search
    void searchByAnyID() const;

    // Gym Statistics
    void viewGymStatisticsSummary() const;
};

#endif