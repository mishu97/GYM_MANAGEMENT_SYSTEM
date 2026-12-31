#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <string>
using namespace std;

class Dashboard {
   private:
    string dashboardTitle;
    int totalMembers;
    int totalTrainers;
    int activeMemberships;
    int expiredMemberships;
    int todayAttendance;
    double monthlyIncome;
    double paymentDue;
    int totalEquipment;
    int availableEquipment;
    int totalWorkoutSchedules;
    int totalDietPlans;
    int totalNotifications;

   public:
    Dashboard();

    void setDashboardTitle(const string& title);
    string getDashboardTitle() const;

    void setTotalMembers(int value);
    int getTotalMembers() const;

    void setTotalTrainers(int value);
    int getTotalTrainers() const;

    void setActiveMemberships(int value);
    int getActiveMemberships() const;

    void setExpiredMemberships(int value);
    int getExpiredMemberships() const;

    void setTodayAttendance(int value);
    int getTodayAttendance() const;

    void setMonthlyIncome(double value);
    double getMonthlyIncome() const;

    void setPaymentDue(double value);
    double getPaymentDue() const;

    void setTotalEquipment(int value);
    int getTotalEquipment() const;

    void setAvailableEquipment(int value);
    int getAvailableEquipment() const;

    void setTotalWorkoutSchedules(int value);
    int getTotalWorkoutSchedules() const;

    void setTotalDietPlans(int value);
    int getTotalDietPlans() const;

    void setTotalNotifications(int value);
    int getTotalNotifications() const;
};

#endif