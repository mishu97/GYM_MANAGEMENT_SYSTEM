#ifndef GENERATE_REPORT_H
#define GENERATE_REPORT_H

#include <string>
using namespace std;

class GenerateReport {
   public:
    void memberInformationReport() const;
    void trainerInformationReport() const;
    void membershipReport() const;
    void attendanceReport() const;
    void paymentReport() const;
    void workoutScheduleReport() const;
    void equipmentReport() const;
    void dietPlanNutritionReport() const;
    void monthlyIncomeReport() const;
    void monthlyExpenseReport() const;
    void memberActivityReport() const;
    void completeGymSummaryReport() const;
};

#endif