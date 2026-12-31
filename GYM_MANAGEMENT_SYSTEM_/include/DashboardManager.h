#ifndef DASHBOARD_MANAGER_H
#define DASHBOARD_MANAGER_H

#include "Dashboard.h"

class DashboardManager {
   public:
    void totalMembersOverview() const;
    void totalTrainersOverview() const;
    void activeMembershipOverview() const;
    void expiredMembershipOverview() const;
    void todayAttendanceOverview() const;
    void monthlyIncomeOverview() const;
    void paymentDueOverview() const;
    void equipmentStatusOverview() const;
    void workoutScheduleOverview() const;
    void dietPlanOverview() const;
    void notificationOverview() const;
    void completeGymDashboard() const;
};

#endif