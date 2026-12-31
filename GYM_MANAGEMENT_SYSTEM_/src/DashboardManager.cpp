#include "DashboardManager.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

namespace {

const string DATA_PATH = "data/";

int countRecords(const string& filename) {
    ifstream file(DATA_PATH + filename);

    if (!file.is_open()) {
        return 0;
    }

    string line;
    int count = 0;

    while (getline(file, line)) {
        if (!line.empty()) {
            count++;
        }
    }

    return count;
}

void showOverview(const string& title, const string& filename) {
    cout << "\n========================================\n";
    cout << "       " << title << "\n";
    cout << "========================================\n";

    cout << "Total Records: " << countRecords(filename) << "\n";

    cout << "========================================\n";
}

void showCombinedOverview(const string& title, const vector<string>& filenames) {
    cout << "\n========================================\n";
    cout << "       " << title << "\n";
    cout << "========================================\n";

    int total = 0;

    for (const string& filename : filenames) {
        int count = countRecords(filename);

        cout << left << setw(30) << filename << count << "\n";

        total += count;
    }

    cout << "----------------------------------------\n";
    cout << left << setw(30) << "Total Records:" << total << "\n";

    cout << "========================================\n";
}

}  // namespace

// 1. Total Members Overview
void DashboardManager::totalMembersOverview() const {
    showOverview("TOTAL MEMBERS OVERVIEW", "members.txt");
}

// 2. Total Trainers Overview
void DashboardManager::totalTrainersOverview() const {
    showOverview("TOTAL TRAINERS OVERVIEW", "trainers.txt");
}

// 3. Active Membership Overview
void DashboardManager::activeMembershipOverview() const {
    showOverview("ACTIVE MEMBERSHIP OVERVIEW", "member_memberships.txt");
}

// 4. Expired Membership Overview
void DashboardManager::expiredMembershipOverview() const {
    showOverview("EXPIRED MEMBERSHIP OVERVIEW", "member_memberships.txt");
}

// 5. Today's Attendance Overview
void DashboardManager::todayAttendanceOverview() const {
    showOverview("TODAY'S ATTENDANCE OVERVIEW", "attendance.txt");
}

// 6. Monthly Income Overview
void DashboardManager::monthlyIncomeOverview() const {
    showOverview("MONTHLY INCOME OVERVIEW", "payments.txt");
}

// 7. Payment Due Overview
void DashboardManager::paymentDueOverview() const {
    showOverview("PAYMENT DUE OVERVIEW", "payments.txt");
}

// 8. Equipment Status Overview
void DashboardManager::equipmentStatusOverview() const {
    showCombinedOverview("EQUIPMENT STATUS OVERVIEW",
                         {"equipment.txt", "equipment_maintenance.txt"});
}

// 9. Workout Schedule Overview
void DashboardManager::workoutScheduleOverview() const {
    showOverview("WORKOUT SCHEDULE OVERVIEW", "workout_schedules.txt");
}

// 10. Diet Plan Overview
void DashboardManager::dietPlanOverview() const {
    showCombinedOverview("DIET PLAN OVERVIEW",
                         {"diet_plans.txt", "diet_meals.txt", "diet_progress.txt"});
}

// 11. Notification Overview
void DashboardManager::notificationOverview() const {
    showOverview("NOTIFICATION OVERVIEW", "notifications.txt");
}

// 12. Complete Gym Dashboard
void DashboardManager::completeGymDashboard() const {
    cout << "\n";
    cout << "============================================\n";
    cout << "          COMPLETE GYM DASHBOARD\n";
    cout << "============================================\n";

    cout << left << setw(30) << "Total Members:" << countRecords("members.txt") << "\n";

    cout << left << setw(30) << "Total Trainers:" << countRecords("trainers.txt") << "\n";

    cout << left << setw(30) << "Membership Records:" << countRecords("member_memberships.txt")
         << "\n";

    cout << left << setw(30) << "Attendance Records:" << countRecords("attendance.txt") << "\n";

    cout << left << setw(30) << "Payment Records:" << countRecords("payments.txt") << "\n";

    cout << left << setw(30) << "Workout Schedules:" << countRecords("workout_schedules.txt")
         << "\n";

    cout << left << setw(30) << "Equipment Records:" << countRecords("equipment.txt") << "\n";

    cout << left << setw(30) << "Diet Plans:" << countRecords("diet_plans.txt") << "\n";

    cout << left << setw(30) << "Diet Meals:" << countRecords("diet_meals.txt") << "\n";

    cout << left << setw(30) << "Nutrition Progress:" << countRecords("diet_progress.txt") << "\n";

    cout << left << setw(30) << "Notifications:" << countRecords("notifications.txt") << "\n";

    cout << "============================================\n";
}