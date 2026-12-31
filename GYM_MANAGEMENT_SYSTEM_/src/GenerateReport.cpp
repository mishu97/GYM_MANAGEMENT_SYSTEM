#include "GenerateReport.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

namespace {

const string DATA_PATH = "data/";

vector<string> splitRecord(const string& line) {
    vector<string> fields;
    string field;
    stringstream ss(line);

    while (getline(ss, field, '|')) {
        fields.push_back(field);
    }

    return fields;
}

void displayFileReport(const string& title, const string& filename) {
    ifstream file(DATA_PATH + filename);

    cout << "\n========================================\n";
    cout << "          " << title << "\n";
    cout << "========================================\n";

    if (!file.is_open()) {
        cout << "Report file not found: " << filename << "\n";
        return;
    }

    string line;
    int count = 0;

    while (getline(file, line)) {
        if (!line.empty()) {
            cout << line << "\n";
            count++;
        }
    }

    cout << "----------------------------------------\n";
    cout << "Total Records: " << count << "\n";
}

void displayCombinedReport(const string& title, const vector<string>& filenames) {
    cout << "\n========================================\n";
    cout << "          " << title << "\n";
    cout << "========================================\n";

    int total = 0;

    for (const string& filename : filenames) {
        ifstream file(DATA_PATH + filename);

        cout << "\n--- " << filename << " ---\n";

        if (!file.is_open()) {
            cout << "File not found.\n";
            continue;
        }

        string line;
        int count = 0;

        while (getline(file, line)) {
            if (!line.empty()) {
                cout << line << "\n";
                count++;
                total++;
            }
        }

        cout << "Records: " << count << "\n";
    }

    cout << "\nTotal Records: " << total << "\n";
}

int countFileRecords(const string& filename) {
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

}  // namespace

void GenerateReport::memberInformationReport() const {
    displayFileReport("MEMBER INFORMATION REPORT", "members.txt");
}

void GenerateReport::trainerInformationReport() const {
    displayFileReport("TRAINER INFORMATION REPORT", "trainers.txt");
}

void GenerateReport::membershipReport() const {
    displayCombinedReport("MEMBERSHIP REPORT", {"membership_plans.txt", "member_memberships.txt"});
}

void GenerateReport::attendanceReport() const {
    displayFileReport("ATTENDANCE REPORT", "attendance.txt");
}

void GenerateReport::paymentReport() const {
    displayFileReport("PAYMENT REPORT", "payments.txt");
}

void GenerateReport::workoutScheduleReport() const {
    displayFileReport("WORKOUT SCHEDULE REPORT", "workout_schedules.txt");
}

void GenerateReport::equipmentReport() const {
    displayCombinedReport("EQUIPMENT REPORT", {"equipment.txt", "equipment_maintenance.txt",
                                               "equipment_purchase.txt", "equipment_usage.txt"});
}

void GenerateReport::dietPlanNutritionReport() const {
    displayCombinedReport("DIET PLAN AND NUTRITION REPORT",
                          {"diet_plans.txt", "diet_meals.txt", "diet_progress.txt"});
}

void GenerateReport::monthlyIncomeReport() const {
    displayFileReport("MONTHLY INCOME REPORT - PAYMENT DATA", "payments.txt");
}

void GenerateReport::monthlyExpenseReport() const {
    displayCombinedReport("MONTHLY EXPENSE REPORT - EQUIPMENT DATA",
                          {"equipment_purchase.txt", "equipment_maintenance.txt"});
}

void GenerateReport::memberActivityReport() const {
    displayCombinedReport("MEMBER ACTIVITY REPORT",
                          {"members.txt", "attendance.txt", "member_memberships.txt",
                           "workout_schedules.txt", "diet_progress.txt"});
}

void GenerateReport::completeGymSummaryReport() const {
    cout << "\n========================================\n";
    cout << "       COMPLETE GYM SUMMARY REPORT\n";
    cout << "========================================\n";

    cout << left << setw(30) << "Members:" << countFileRecords("members.txt") << "\n";

    cout << left << setw(30) << "Trainers:" << countFileRecords("trainers.txt") << "\n";

    cout << left << setw(30) << "Membership Plans:" << countFileRecords("membership_plans.txt")
         << "\n";

    cout << left << setw(30) << "Member Memberships:" << countFileRecords("member_memberships.txt")
         << "\n";

    cout << left << setw(30) << "Attendance Records:" << countFileRecords("attendance.txt") << "\n";

    cout << left << setw(30) << "Payment Records:" << countFileRecords("payments.txt") << "\n";

    cout << left << setw(30) << "Workout Schedules:" << countFileRecords("workout_schedules.txt")
         << "\n";

    cout << left << setw(30) << "Equipment:" << countFileRecords("equipment.txt") << "\n";

    cout << left << setw(30) << "Diet Plans:" << countFileRecords("diet_plans.txt") << "\n";

    cout << left << setw(30) << "Diet Meals:" << countFileRecords("diet_meals.txt") << "\n";

    cout << left << setw(30) << "Nutrition Progress:" << countFileRecords("diet_progress.txt")
         << "\n";

    cout << "========================================\n";
}