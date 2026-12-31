#include "SearchInformationManager.h"

#include <fstream>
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

bool containsExactField(const string& line, const string& searchID) {
    vector<string> fields = splitRecord(line);

    for (const string& field : fields) {
        if (field == searchID) {
            return true;
        }
    }

    return false;
}

int countRecords(const string& fileName) {
    ifstream file(DATA_PATH + fileName);

    if (!file.is_open()) {
        return 0;
    }

    int count = 0;
    string line;

    while (getline(file, line)) {
        if (!line.empty()) {
            count++;
        }
    }

    return count;
}

void searchFile(const string& fileName, const string& searchID, const string& title) {
    ifstream file(DATA_PATH + fileName);

    cout << "\n--- " << title << " ---\n";

    if (!file.is_open()) {
        cout << "Unable to open file: " << fileName << endl;
        return;
    }

    string line;
    bool found = false;

    while (getline(file, line)) {
        if (!line.empty() && containsExactField(line, searchID)) {
            cout << line << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No record found.\n";
    }
}

void searchMultipleFiles(const vector<pair<string, string>>& files, const string& searchID) {
    bool foundAny = false;

    for (const auto& item : files) {
        ifstream file(DATA_PATH + item.first);

        cout << "\n--- " << item.second << " ---\n";

        if (!file.is_open()) {
            cout << "Unable to open file.\n";
            continue;
        }

        string line;
        bool foundInFile = false;

        while (getline(file, line)) {
            if (!line.empty() && containsExactField(line, searchID)) {
                cout << line << endl;
                foundInFile = true;
                foundAny = true;
            }
        }

        if (!foundInFile) {
            cout << "No record found.\n";
        }
    }

    if (!foundAny) {
        cout << "\nNo matching information found for ID: " << searchID << endl;
    }
}

string readSearchID(const string& prompt) {
    string id;

    cout << prompt;
    getline(cin >> ws, id);

    return id;
}

}  // namespace

// 1. Search Member Information
void SearchInformationManager::searchMemberInformation() const {
    string id = readSearchID("Enter Member ID: ");

    searchFile("members.txt", id, "Member Information");
}

// 2. Search Trainer Information
void SearchInformationManager::searchTrainerInformation() const {
    string id = readSearchID("Enter Trainer ID: ");

    searchFile("trainers.txt", id, "Trainer Information");
}

// 3. Search Membership Information
void SearchInformationManager::searchMembershipInformation() const {
    string id = readSearchID("Enter Membership ID / Member ID / Plan ID: ");

    searchMultipleFiles({{"member_memberships.txt", "Member Membership Records"},
                         {"membership_plans.txt", "Membership Plan Records"}},
                        id);
}

// 4. Search Attendance Information
void SearchInformationManager::searchAttendanceInformation() const {
    string id = readSearchID("Enter Attendance ID / Member ID: ");

    searchFile("attendance.txt", id, "Attendance Information");
}

// 5. Search Payment Information
void SearchInformationManager::searchPaymentInformation() const {
    string id = readSearchID("Enter Payment ID / Member ID: ");

    searchFile("payments.txt", id, "Payment Information");
}

// 6. Search Workout Schedule Information
void SearchInformationManager::searchWorkoutScheduleInformation() const {
    string id = readSearchID("Enter Schedule ID / Member ID / Trainer ID: ");

    searchFile("workout_schedules.txt", id, "Workout Schedule Information");
}

// 7. Search Equipment Information
void SearchInformationManager::searchEquipmentInformation() const {
    string id = readSearchID("Enter Equipment ID: ");

    searchMultipleFiles({{"equipment.txt", "Equipment Records"},
                         {"equipment_maintenance.txt", "Equipment Maintenance Records"},
                         {"equipment_purchase.txt", "Equipment Purchase Records"},
                         {"equipment_usage.txt", "Equipment Usage Records"}},
                        id);
}

// 8. Search Diet Plan Information
void SearchInformationManager::searchDietPlanInformation() const {
    string id = readSearchID("Enter Diet Plan ID / Member ID: ");

    searchFile("diet_plans.txt", id, "Diet Plan Information");
}

// 9. Search Meal Information
void SearchInformationManager::searchMealInformation() const {
    string id = readSearchID("Enter Meal ID / Diet Plan ID: ");

    searchFile("diet_meals.txt", id, "Meal Information");
}

// 10. Search Nutrition Progress
void SearchInformationManager::searchNutritionProgress() const {
    string id = readSearchID("Enter Progress ID / Diet Plan ID / Member ID: ");

    searchFile("diet_progress.txt", id, "Nutrition Progress Information");
}

// 11. View Gym Statistics Summary
void SearchInformationManager::viewGymStatisticsSummary() const {
    cout << "\n========================================\n";
    cout << "       GYM STATISTICS SUMMARY\n";
    cout << "========================================\n";

    cout << "\n--- Member & Trainer Statistics ---\n";
    cout << "Total Active Members: " << countRecords("members.txt") << endl;

    cout << "Total Deleted Members: " << countRecords("deleted_members.txt") << endl;

    cout << "Total Active Trainers: " << countRecords("trainers.txt") << endl;

    cout << "Total Deleted Trainers: " << countRecords("deleted_trainers.txt") << endl;

    cout << "\n--- Membership Statistics ---\n";
    cout << "Total Membership Plans: " << countRecords("membership_plans.txt") << endl;

    cout << "Total Member Memberships: " << countRecords("member_memberships.txt") << endl;

    cout << "\n--- Attendance & Payment Statistics ---\n";
    cout << "Total Attendance Records: " << countRecords("attendance.txt") << endl;

    cout << "Total Payment Records: " << countRecords("payments.txt") << endl;

    cout << "\n--- Workout Statistics ---\n";
    cout << "Total Workout Schedules: " << countRecords("workout_schedules.txt") << endl;

    cout << "\n--- Equipment Statistics ---\n";
    cout << "Total Equipment Records: " << countRecords("equipment.txt") << endl;

    cout << "Total Maintenance Records: " << countRecords("equipment_maintenance.txt") << endl;

    cout << "Total Purchase Records: " << countRecords("equipment_purchase.txt") << endl;

    cout << "Total Usage Records: " << countRecords("equipment_usage.txt") << endl;

    cout << "\n--- Diet & Nutrition Statistics ---\n";
    cout << "Total Diet Plans: " << countRecords("diet_plans.txt") << endl;

    cout << "Total Meal Records: " << countRecords("diet_meals.txt") << endl;

    cout << "Total Nutrition Progress Records: " << countRecords("diet_progress.txt") << endl;

    cout << "\n========================================\n";
}

// 12. Search by Any ID
void SearchInformationManager::searchByAnyID() const {
    string id = readSearchID("Enter Any Record ID: ");

    cout << "\n========================================\n";
    cout << "          GENERAL ID SEARCH\n";
    cout << "========================================\n";

    searchMultipleFiles({{"members.txt", "Member Records"},
                         {"trainers.txt", "Trainer Records"},
                         {"membership_plans.txt", "Membership Plan Records"},
                         {"member_memberships.txt", "Member Membership Records"},
                         {"attendance.txt", "Attendance Records"},
                         {"payments.txt", "Payment Records"},
                         {"workout_schedules.txt", "Workout Schedule Records"},
                         {"equipment.txt", "Equipment Records"},
                         {"equipment_maintenance.txt", "Equipment Maintenance Records"},
                         {"equipment_purchase.txt", "Equipment Purchase Records"},
                         {"equipment_usage.txt", "Equipment Usage Records"},
                         {"diet_plans.txt", "Diet Plan Records"},
                         {"diet_meals.txt", "Meal Records"},
                         {"diet_progress.txt", "Nutrition Progress Records"},
                         {"deleted_members.txt", "Deleted Member Records"},
                         {"deleted_trainers.txt", "Deleted Trainer Records"}},
                        id);
}