#include <iostream>
#include <limits>

#include "AdminManager.h"
#include "AttendanceManager.h"
#include "DashboardManager.h"
#include "DietPlanManager.h"
#include "EquipmentManager.h"
#include "GenerateReport.h"
#include "MemberManager.h"
#include "MembershipManager.h"
#include "NotificationManager.h"
#include "PaymentManager.h"
#include "SearchInformationManager.h"
#include "TrainerManager.h"
#include "WorkoutScheduleManager.h"

using namespace std;

// Clear input buffer
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Read menu choice
int readChoice() {
    int choice;

    while (true) {
        cout << "Enter choice: ";

        if (cin >> choice) {
            clearInput();
            return choice;
        }

        cout << "Invalid input. Please enter a number.\n";
        clearInput();
    }
}

// Member Menu
void memberMenu(MemberManager& manager) {
    int choice;

    do {
        cout << "\n========== MEMBER MANAGEMENT ==========\n"
             << "1. Add New Member\n"
             << "2. View All Members\n"
             << "3. Search Member\n"
             << "4. Delete Member\n"
             << "5. View Deleted Members\n"
             << "6. Update Member Information\n"
             << "0. Back to Main Menu\n";

        choice = readChoice();

        switch (choice) {
            case 1:
                manager.addMember();
                break;

            case 2:
                manager.viewMembers();
                break;

            case 3:
                manager.searchMember();
                break;

            case 4:
                manager.deleteMember();
                break;

            case 5:
                manager.viewDeletedMembers();
                break;

            case 6:
                manager.updateMember();
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// Trainer Menu
void trainerMenu(TrainerManager& manager) {
    int choice;

    do {
        cout << "\n========== TRAINER MANAGEMENT ==========\n"
             << "1. Add New Trainer\n"
             << "2. View All Trainers\n"
             << "3. Search Trainer\n"
             << "4. Delete Trainer\n"
             << "5. View Deleted Trainers\n"
             << "6. Update Trainer Information\n"
             << "0. Back to Main Menu\n";

        choice = readChoice();

        switch (choice) {
            case 1:
                manager.addTrainer();
                break;

            case 2:
                manager.viewTrainers();
                break;

            case 3:
                manager.searchTrainer();
                break;

            case 4:
                manager.deleteTrainer();
                break;

            case 5:
                manager.viewDeletedTrainers();
                break;

            case 6:
                manager.updateTrainer();
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// Membership Menu
void membershipMenu(MembershipManager& manager) {
    int choice;

    do {
        cout << "\n========== MEMBERSHIP MANAGEMENT ==========\n"
             << "1. Create Membership Plan\n"
             << "2. View All Membership Plans\n"
             << "3. Search Membership Plan\n"
             << "4. Assign Membership to Member\n"
             << "5. View Member Membership\n"
             << "6. Renew Membership\n"
             << "7. Check Expired Memberships\n"
             << "0. Back to Main Menu\n";

        choice = readChoice();

        switch (choice) {
            case 1:
                manager.createPlan();
                break;

            case 2:
                manager.viewPlans();
                break;

            case 3:
                manager.searchPlan();
                break;

            case 4:
                manager.assignMembership();
                break;

            case 5:
                manager.viewMemberMembership();
                break;

            case 6:
                manager.renewMembership();
                break;

            case 7:
                manager.checkExpiredMemberships();
                break;

            case 0:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// Attendance Menu
void attendanceMenu(AttendanceManager& manager) {
    int choice;

    do {
        cout << "\n========== ATTENDANCE MANAGEMENT ==========\n"
             << "1. Mark Member Attendance\n"
             << "2. View All Attendance\n"
             << "3. Search Attendance by Member ID\n"
             << "4. View Attendance by Date\n"
             << "5. View Member Attendance History\n"
             << "6. Attendance Summary\n"
             << "0. Back to Main Menu\n";

        choice = readChoice();

        switch (choice) {
            case 1:
                manager.markAttendance();
                break;

            case 2:
                manager.viewAllAttendance();
                break;

            case 3:
                manager.searchAttendanceByMemberID();
                break;

            case 4:
                manager.viewAttendanceByDate();
                break;

            case 5:
                manager.viewMemberAttendanceHistory();
                break;

            case 6:
                manager.attendanceSummary();
                break;

            case 0:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// Payment Menu
void paymentMenu(PaymentManager& manager) {
    int choice;

    do {
        cout << "\n========== PAYMENT MANAGEMENT ==========\n"
             << "1. Record Member Payment\n"
             << "2. View All Payments\n"
             << "3. Search Payment by Member ID\n"
             << "4. View Payment History\n"
             << "5. Check Member Due\n"
             << "6. Generate Payment Receipt\n"
             << "7. Payment Summary\n"
             << "0. Back to Main Menu\n";

        choice = readChoice();

        switch (choice) {
            case 1:
                manager.recordPayment();
                break;

            case 2:
                manager.viewAllPayments();
                break;

            case 3:
                manager.searchPaymentByMemberID();
                break;

            case 4:
                manager.viewPaymentHistory();
                break;

            case 5:
                manager.checkMemberDue();
                break;

            case 6:
                manager.generatePaymentReceipt();
                break;

            case 7:
                manager.paymentSummary();
                break;

            case 0:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);
}

// Workout Schedule Menu

void workoutScheduleMenu(WorkoutScheduleManager& manager) {
    int choice;

    do {
        cout << "\n========== WORKOUT SCHEDULE MANAGEMENT ==========\n"
             << "1. Create Workout Schedule\n"
             << "2. View All Workout Schedules\n"
             << "3. Search Schedule by Member ID\n"
             << "4. Search Schedule by Trainer ID\n"
             << "5. Update Workout Schedule\n"
             << "6. Delete Workout Schedule\n"
             << "7. View Member Workout Plan\n"
             << "8. Daily Workout Schedule\n"
             << "9. Weekly Workout Plan\n"
             << "10. Monthly Workout Report\n"
             << "11. Trainer-wise Schedule Report\n"
             << "12. Member-wise Workout Progress\n"
             << "13. Schedule Conflict Checking\n"
             << "14. Update Workout Completion Status\n"
             << "0. Back to Main Menu\n";

        choice = readChoice();

        switch (choice) {
            case 1:
                manager.createWorkoutSchedule();
                break;

            case 2:
                manager.viewAllWorkoutSchedules();
                break;

            case 3:
                manager.searchScheduleByMemberID();
                break;

            case 4:
                manager.searchScheduleByTrainerID();
                break;

            case 5:
                manager.updateWorkoutSchedule();
                break;

            case 6:
                manager.deleteWorkoutSchedule();
                break;

            case 7:
                manager.viewMemberWorkoutPlan();
                break;

            case 8:
                manager.dailyWorkoutSchedule();
                break;

            case 9:
                manager.weeklyWorkoutPlan();
                break;

            case 10:
                manager.monthlyWorkoutReport();
                break;

            case 11:
                manager.trainerWiseScheduleReport();
                break;

            case 12:
                manager.memberWiseWorkoutProgress();
                break;

            case 13:
                manager.checkScheduleConflict();
                break;

            case 14:
                manager.updateWorkoutCompletionStatus();
                break;

            case 0:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);
}

// Equipment Menu
void equipmentMenu(EquipmentManager& manager) {
    int choice;

    do {
        cout << "\n========== EQUIPMENT MANAGEMENT ==========\n"
             << "1. Add New Equipment\n"
             << "2. View All Equipment\n"
             << "3. Search Equipment by ID\n"
             << "4. Update Equipment Information\n"
             << "5. Delete Equipment\n"
             << "6. Track Equipment Quantity\n"
             << "7. Add Maintenance Record\n"
             << "8. View Equipment Condition Status\n"
             << "9. Low Stock Alert\n"
             << "10. Equipment Usage Report\n"
             << "11. Search Equipment by Name\n"
             << "12. Add Purchase Record\n"
             << "13. View Maintenance History\n"
             << "14. Update Equipment Status\n"
             << "0. Back to Main Menu\n";

        choice = readChoice();

        switch (choice) {
            case 1:
                manager.addNewEquipment();
                break;
            case 2:
                manager.viewAllEquipment();
                break;
            case 3:
                manager.searchEquipmentByID();
                break;
            case 4:
                manager.updateEquipment();
                break;
            case 5:
                manager.deleteEquipment();
                break;
            case 6:
                manager.trackEquipmentQuantity();
                break;
            case 7:
                manager.addMaintenanceRecord();
                break;
            case 8:
                manager.viewEquipmentConditionStatus();
                break;
            case 9:
                manager.lowStockAlert();
                break;
            case 10:
                manager.equipmentUsageReport();
                break;
            case 11:
                manager.searchEquipmentByName();
                break;
            case 12:
                manager.addPurchaseRecord();
                break;
            case 13:
                manager.viewMaintenanceHistory();
                break;
            case 14:
                manager.updateEquipmentStatus();
                break;
            case 0:
                cout << "Returning to Main Menu...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);
}
// Diet Plan Menu
void dietPlanMenu(DietPlanManager& manager) {
    int choice;

    do {
        cout << "\n========================================\n";
        cout << "       DIET PLAN & NUTRITION MANAGEMENT\n";
        cout << "========================================\n";

        cout << "\n--- Basic Diet Plan Features ---\n";
        cout << "1. Create Diet Plan\n";
        cout << "2. View All Diet Plans\n";
        cout << "3. Search Diet Plan by ID\n";
        cout << "4. Update Diet Plan\n";
        cout << "5. Delete Diet Plan\n";
        cout << "6. Search Diet Plan by Member ID\n";
        cout << "7. Assign Diet Plan to Member\n";

        cout << "\n--- Advanced Diet Plan Features ---\n";
        cout << "8. Add Meal to Diet Plan\n";
        cout << "9. Daily Meal Schedule\n";
        cout << "10. Weekly Diet Plan\n";
        cout << "11. Monthly Nutrition Report\n";
        cout << "12. Calorie Tracking\n";
        cout << "13. Update Meal Completion Status\n";
        cout << "14. Member-wise Nutrition Progress\n";
        cout << "15. Update Diet Plan Status\n";

        cout << "\n0. Back to Main Menu\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                manager.createDietPlan();
                break;

            case 2:
                manager.viewAllDietPlans();
                break;

            case 3:
                manager.searchDietPlanByID();
                break;

            case 4:
                manager.updateDietPlan();
                break;

            case 5:
                manager.deleteDietPlan();
                break;

            case 6:
                manager.searchDietPlanByMemberID();
                break;

            case 7:
                manager.assignDietPlanToMember();
                break;

            case 8:
                manager.addMealToDietPlan();
                break;

            case 9:
                manager.dailyMealSchedule();
                break;

            case 10:
                manager.weeklyDietPlan();
                break;

            case 11:
                manager.monthlyNutritionReport();
                break;

            case 12:
                manager.calorieTracking();
                break;

            case 13:
                manager.updateMealCompletionStatus();
                break;

            case 14:
                manager.memberWiseNutritionProgress();
                break;

            case 15:
                manager.updateDietPlanStatus();
                break;

            case 0:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 0);
}
// Search Information Menu
void searchInformationMenu(SearchInformationManager& searchManager) {
    int choice;

    do {
        cout << "\n========================================\n";
        cout << "       SEARCH INFORMATION MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. Search Member Information\n";
        cout << "2. Search Trainer Information\n";
        cout << "3. Search Membership Information\n";
        cout << "4. Search Attendance Information\n";
        cout << "5. Search Payment Information\n";
        cout << "6. Search Workout Schedule Information\n";
        cout << "7. Search Equipment Information\n";
        cout << "8. Search Diet Plan Information\n";
        cout << "9. Search Meal Information\n";
        cout << "10. Search Nutrition Progress\n";
        cout << "11. View Gym Statistics Summary\n";
        cout << "12. Search by Any ID\n";
        cout << "0. Back to Main Menu\n";
        cout << "========================================\n";
        cout << "Enter your choice: ";

        choice = readChoice();

        switch (choice) {
            case 1:
                searchManager.searchMemberInformation();
                break;
            case 2:
                searchManager.searchTrainerInformation();
                break;
            case 3:
                searchManager.searchMembershipInformation();
                break;
            case 4:
                searchManager.searchAttendanceInformation();
                break;
            case 5:
                searchManager.searchPaymentInformation();
                break;
            case 6:
                searchManager.searchWorkoutScheduleInformation();
                break;
            case 7:
                searchManager.searchEquipmentInformation();
                break;
            case 8:
                searchManager.searchDietPlanInformation();
                break;
            case 9:
                searchManager.searchMealInformation();
                break;
            case 10:
                searchManager.searchNutritionProgress();
                break;
            case 11:
                searchManager.viewGymStatisticsSummary();
                break;
            case 12:
                searchManager.searchByAnyID();
                break;
            case 0:
                cout << "Returning to Main Menu...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);
}
// Generate Report Menu
void generateReportMenu(GenerateReport& reportManager) {
    int choice;

    do {
        cout << "\n========================================\n";
        cout << "       GENERATE REPORTS MANAGEMENT\n";
        cout << "========================================\n";

        cout << "1. Member Information Report\n";
        cout << "2. Trainer Information Report\n";
        cout << "3. Membership Report\n";
        cout << "4. Attendance Report\n";
        cout << "5. Payment Report\n";
        cout << "6. Workout Schedule Report\n";
        cout << "7. Equipment Report\n";
        cout << "8. Diet Plan & Nutrition Report\n";
        cout << "9. Monthly Income Report\n";
        cout << "10. Monthly Expense Report\n";
        cout << "11. Member Activity Report\n";
        cout << "12. Complete Gym Summary Report\n";
        cout << "0. Back to Main Menu\n";

        cout << "----------------------------------------\n";
        cout << "Enter your choice: ";

        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                reportManager.memberInformationReport();
                break;

            case 2:
                reportManager.trainerInformationReport();
                break;

            case 3:
                reportManager.membershipReport();
                break;

            case 4:
                reportManager.attendanceReport();
                break;

            case 5:
                reportManager.paymentReport();
                break;

            case 6:
                reportManager.workoutScheduleReport();
                break;

            case 7:
                reportManager.equipmentReport();
                break;

            case 8:
                reportManager.dietPlanNutritionReport();
                break;

            case 9:
                reportManager.monthlyIncomeReport();
                break;

            case 10:
                reportManager.monthlyExpenseReport();
                break;

            case 11:
                reportManager.memberActivityReport();
                break;

            case 12:
                reportManager.completeGymSummaryReport();
                break;

            case 0:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);
}

// Notification Menu
void notificationMenu(NotificationManager& notificationManager) {
    int choice;

    do {
        cout << "\n========================================\n";
        cout << "       NOTIFICATION MANAGEMENT\n";
        cout << "========================================\n";

        cout << "1. Add New Notification\n";
        cout << "2. View All Notifications\n";
        cout << "3. Search Notification by ID\n";
        cout << "4. Search Notification by Member ID\n";
        cout << "5. Send Membership Expiry Notification\n";
        cout << "6. Send Payment Due Notification\n";
        cout << "7. Send Attendance Reminder\n";
        cout << "8. Send Workout Reminder\n";
        cout << "9. Send Diet Plan Reminder\n";
        cout << "10. Update Notification Status\n";
        cout << "11. Delete Notification\n";
        cout << "12. View Notification Summary\n";
        cout << "0. Back to Main Menu\n";

        cout << "----------------------------------------\n";
        cout << "Enter your choice: ";

        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                notificationManager.addNewNotification();
                break;

            case 2:
                notificationManager.viewAllNotifications();
                break;

            case 3:
                notificationManager.searchNotificationByID();
                break;

            case 4:
                notificationManager.searchNotificationByMemberID();
                break;

            case 5:
                notificationManager.sendMembershipExpiryNotification();
                break;

            case 6:
                notificationManager.sendPaymentDueNotification();
                break;

            case 7:
                notificationManager.sendAttendanceReminder();
                break;

            case 8:
                notificationManager.sendWorkoutReminder();
                break;

            case 9:
                notificationManager.sendDietPlanReminder();
                break;

            case 10:
                notificationManager.updateNotificationStatus();
                break;

            case 11:
                notificationManager.deleteNotification();
                break;

            case 12:
                notificationManager.viewNotificationSummary();
                break;

            case 0:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);
}

// Dashboard Menu
void dashboardMenu(DashboardManager& dashboardManager) {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "       DASHBOARD MANAGEMENT\n";
        cout << "====================================\n";
        cout << "1. Total Members Overview\n";
        cout << "2. Total Trainers Overview\n";
        cout << "3. Active Membership Overview\n";
        cout << "4. Expired Membership Overview\n";
        cout << "5. Today's Attendance Overview\n";
        cout << "6. Monthly Income Overview\n";
        cout << "7. Payment Due Overview\n";
        cout << "8. Equipment Status Overview\n";
        cout << "9. Workout Schedule Overview\n";
        cout << "10. Diet Plan Overview\n";
        cout << "11. Notification Overview\n";
        cout << "12. Complete Gym Dashboard\n";
        cout << "0. Back to Main Menu\n";
        cout << "====================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                dashboardManager.totalMembersOverview();
                break;

            case 2:
                dashboardManager.totalTrainersOverview();
                break;

            case 3:
                dashboardManager.activeMembershipOverview();
                break;

            case 4:
                dashboardManager.expiredMembershipOverview();
                break;

            case 5:
                dashboardManager.todayAttendanceOverview();
                break;

            case 6:
                dashboardManager.monthlyIncomeOverview();
                break;

            case 7:
                dashboardManager.paymentDueOverview();
                break;

            case 8:
                dashboardManager.equipmentStatusOverview();
                break;

            case 9:
                dashboardManager.workoutScheduleOverview();
                break;

            case 10:
                dashboardManager.dietPlanOverview();
                break;

            case 11:
                dashboardManager.notificationOverview();
                break;

            case 12:
                dashboardManager.completeGymDashboard();
                break;

            case 0:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 0);
}

// Admin Menu
void adminMenu(AdminManager& adminManager) {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "      ADMIN & ACCOUNT MANAGEMENT\n";
        cout << "====================================\n";
        cout << "1. Create Admin Account\n";
        cout << "2. Admin Login\n";
        cout << "3. View Admin Profile\n";
        cout << "4. Update Admin Profile\n";
        cout << "5. Change Password\n";
        cout << "6. Forgot Password\n";
        cout << "7. View All Admin Accounts\n";
        cout << "8. Search Admin by ID\n";
        cout << "9. Update Admin Role\n";
        cout << "10. Activate / Deactivate Admin\n";
        cout << "11. Delete Admin Account\n";
        cout << "12. View Admin Login History\n";
        cout << "13. Admin Logout\n";
        cout << "0. Back to Main Menu\n";
        cout << "====================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                adminManager.createAdminAccount();
                break;

            case 2:
                adminManager.adminLogin();
                break;

            case 3:
                adminManager.viewAdminProfile();
                break;

            case 4:
                adminManager.updateAdminProfile();
                break;

            case 5:
                adminManager.changePassword();
                break;

            case 6:
                adminManager.forgotPassword();
                break;

            case 7:
                adminManager.viewAllAdminAccounts();
                break;

            case 8:
                adminManager.searchAdminByID();
                break;

            case 9:
                adminManager.updateAdminRole();
                break;

            case 10:
                adminManager.updateAdminStatus();
                break;

            case 11:
                adminManager.deleteAdminAccount();
                break;

            case 12:
                adminManager.viewAdminLoginHistory();
                break;

            case 13:
                adminManager.adminLogout();
                break;

            case 0:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 0);
}

// Main Function

int main() {
    MemberManager memberManager;
    TrainerManager trainerManager;
    MembershipManager membershipManager;
    AttendanceManager attendanceManager;
    PaymentManager paymentManager;
    WorkoutScheduleManager workoutScheduleManager;
    EquipmentManager equipmentManager;
    DietPlanManager dietPlanManager;
    SearchInformationManager searchManager;
    GenerateReport reportManager;
    NotificationManager notificationManager;
    DashboardManager dashboardManager;
    AdminManager adminManager;

    // ADMIN LOGIN SYSTEM
    bool loggedIn = false;

    cout << "\n============================================\n";
    cout << "          GYM MANAGEMENT SYSTEM\n";
    cout << "============================================\n";
    cout << "             ADMIN LOGIN\n";
    cout << "============================================\n";

    while (!loggedIn) {
        loggedIn = adminManager.adminLogin();

        if (!loggedIn) {
            cout << "\nLogin failed!\n";
            cout << "1. Try Again\n";
            cout << "0. Exit System\n";
            cout << "Enter choice: ";

            int loginChoice = readChoice();

            if (loginChoice == 0) {
                cout << "Exiting GYM Management System.\n";
                return 0;
            }
        }
    }

    // MAIN MENU - ONLY AFTER SUCCESSFUL LOGIN

    int choice;

    do {
        cout << "\n============================================\n"
             << "             GYM MANAGEMENT SYSTEM\n"
             << "============================================\n"
             << "1. Member Management\n"
             << "2. Trainer Management\n"
             << "3. Membership Management\n"
             << "4. Attendance Management\n"
             << "5. Payment Management\n"
             << "6. Workout Schedule Management\n"
             << "7. Equipment Management\n"
             << "8. Diet Plan & Nutrition Management\n"
             << "9. Search Information\n"
             << "10. Generate Reports\n"
             << "11. Notification\n"
             << "12. Dashboard\n"
             << "13. Admin & Account\n"
             << "0. Logout\n"
             << "============================================\n";

        choice = readChoice();

        switch (choice) {
            case 1:
                memberMenu(memberManager);
                break;

            case 2:
                trainerMenu(trainerManager);
                break;

            case 3:
                membershipMenu(membershipManager);
                break;

            case 4:
                attendanceMenu(attendanceManager);
                break;

            case 5:
                paymentMenu(paymentManager);
                break;

            case 6:
                workoutScheduleMenu(workoutScheduleManager);
                break;

            case 7:
                equipmentMenu(equipmentManager);
                break;

            case 8:
                dietPlanMenu(dietPlanManager);
                break;

            case 9:
                searchInformationMenu(searchManager);
                break;

            case 10:
                generateReportMenu(reportManager);
                break;

            case 11:
                notificationMenu(notificationManager);
                break;

            case 12:
                dashboardMenu(dashboardManager);
                break;

            case 13:
                adminMenu(adminManager);
                break;

            case 0:
                cout << "\nAdmin logged out successfully!\n";
                cout << "Thank you for using GYM Management System.\n";
                break;

            default:
                cout << "Invalid choice. Please try again.\n";
                break;
        }

    } while (choice != 0);

    return 0;
}
