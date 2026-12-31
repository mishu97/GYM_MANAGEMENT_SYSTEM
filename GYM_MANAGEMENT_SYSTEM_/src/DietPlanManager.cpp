#include "DietPlanManager.h"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "DietPlan.h"
#include "IDGenerator.h"

using namespace std;

namespace {

const string DIET_PLAN_FILE = "data/diet_plans.txt";
const string DIET_MEAL_FILE = "data/diet_meals.txt";
const string DIET_PROGRESS_FILE = "data/diet_progress.txt";
const string MEMBER_FILE = "data/members.txt";

// Split file record
vector<string> splitRecord(const string& line) {
    vector<string> fields;
    string field;
    stringstream ss(line);

    while (getline(ss, field, '|')) {
        fields.push_back(field);
    }

    return fields;
}

// Read text safely
string readText(const string& prompt) {
    string value;

    while (true) {
        cout << prompt;
        getline(cin, value);

        if (value.empty() || value.find('|') != string::npos) {
            cout << "Invalid input. Try again.\n";
        } else {
            return value;
        }
    }
}

// Read positive integer
int readPositiveInt(const string& prompt) {
    int value;

    while (true) {
        cout << prompt;

        if (cin >> value && value > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Please enter a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Read non-negative calorie value
double readCalories(const string& prompt) {
    double value;

    while (true) {
        cout << prompt;

        if (cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid calorie value.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Check valid date format YYYY-MM-DD
bool validDate(const string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (size_t i = 0; i < date.size(); i++) {
        if (i == 4 || i == 7) {
            continue;
        }

        if (date[i] < '0' || date[i] > '9') {
            return false;
        }
    }

    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    if (year < 1900 || month < 1 || month > 12) {
        return false;
    }

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    bool leapYear = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);

    if (leapYear) {
        daysInMonth[1] = 29;
    }

    return day >= 1 && day <= daysInMonth[month - 1];
}

// Read valid date
string readDate(const string& prompt) {
    string date;

    while (true) {
        cout << prompt;
        getline(cin, date);

        if (validDate(date)) {
            return date;
        }

        cout << "Invalid date. Use YYYY-MM-DD format.\n";
    }
}

// Check member exists
bool memberExists(const string& id) {
    ifstream file(MEMBER_FILE);
    string line;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (!fields.empty() && fields[0] == id) {
            return true;
        }
    }

    return false;
}

// Find diet plan
bool findDietPlan(const string& id, DietPlan& plan) {
    ifstream file(DIET_PLAN_FILE);
    string line;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (fields.size() == 9 && fields[0] == id) {
            try {
                plan = DietPlan(fields[0], fields[1], fields[2], fields[3], stoi(fields[4]),
                                stod(fields[5]), fields[6], fields[7], fields[8]);

                return true;
            } catch (...) {
                return false;
            }
        }
    }

    return false;
}

// Read all diet plans
vector<DietPlan> readAllDietPlans() {
    vector<DietPlan> list;

    ifstream file(DIET_PLAN_FILE);
    string line;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (fields.size() == 9) {
            try {
                list.emplace_back(fields[0], fields[1], fields[2], fields[3], stoi(fields[4]),
                                  stod(fields[5]), fields[6], fields[7], fields[8]);
            } catch (...) {
                // Skip invalid records
            }
        }
    }

    return list;
}

// Display diet plan
void displayDietPlan(const DietPlan& plan) {
    cout << "\nDiet Plan ID       : " << plan.getDietPlanID()
         << "\nMember ID          : " << plan.getMemberID()
         << "\nPlan Name          : " << plan.getPlanName()
         << "\nGoal               : " << plan.getGoal()
         << "\nDuration           : " << plan.getDurationDays() << " days"
         << "\nDaily Calorie Goal : " << fixed << setprecision(2) << plan.getDailyCalorieTarget()
         << "\nStart Date         : " << plan.getStartDate()
         << "\nEnd Date           : " << plan.getEndDate()
         << "\nStatus             : " << plan.getStatus() << "\n";
}

// Save all diet plans
bool saveAllDietPlans(const vector<DietPlan>& list) {
    const string tempFile = DIET_PLAN_FILE + ".tmp";
    const string backupFile = DIET_PLAN_FILE + ".bak";

    {
        ofstream file(tempFile);

        if (!file) {
            return false;
        }

        for (const auto& plan : list) {
            file << plan.toFileString() << '\n';
        }

        if (!file) {
            file.close();
            remove(tempFile.c_str());
            return false;
        }
    }

    ifstream check(DIET_PLAN_FILE);
    bool originalExists = check.good();
    check.close();

    if (originalExists) {
        remove(backupFile.c_str());

        if (rename(DIET_PLAN_FILE.c_str(), backupFile.c_str()) != 0) {
            remove(tempFile.c_str());
            return false;
        }
    }

    if (rename(tempFile.c_str(), DIET_PLAN_FILE.c_str()) != 0) {
        if (originalExists) {
            rename(backupFile.c_str(), DIET_PLAN_FILE.c_str());
        }

        remove(tempFile.c_str());
        return false;
    }

    if (originalExists) {
        remove(backupFile.c_str());
    }

    return true;
}

// Validate diet plan status
bool validPlanStatus(const string& status) {
    return status == "Active" || status == "Inactive" || status == "Completed";
}

}  // namespace
// 1. Create Diet Plan
void DietPlanManager::createDietPlan() {
    cout << "\n========== CREATE DIET PLAN ==========\n";

    string memberID = readText("Enter Member ID: ");

    if (!memberExists(memberID)) {
        cout << "Member not found.\n";
        return;
    }

    string planName = readText("Enter Diet Plan Name: ");
    string goal = readText("Enter Fitness Goal: ");
    int duration = readPositiveInt("Enter Duration (Days): ");
    double calories = readCalories("Enter Daily Calorie Target: ");
    string startDate = readDate("Enter Start Date (YYYY-MM-DD): ");
    string endDate = readDate("Enter End Date (YYYY-MM-DD): ");

    if (endDate <= startDate) {
        cout << "End date must be after start date.\n";
        return;
    }

    string id = IDGenerator::generateID("DP");

    DietPlan plan(id, memberID, planName, goal, duration, calories, startDate, endDate, "Active");

    ofstream file(DIET_PLAN_FILE, ios::app);

    if (!file) {
        cout << "Unable to open diet plan file.\n";
        return;
    }

    file << plan.toFileString() << '\n';

    if (!file) {
        cout << "Error saving diet plan.\n";
        return;
    }

    cout << "\nDiet Plan created successfully!\n";
    cout << "Generated Diet Plan ID: " << id << '\n';
}

// 2. View All Diet Plans
void DietPlanManager::viewAllDietPlans() const {
    cout << "\n========== ALL DIET PLANS ==========\n";

    vector<DietPlan> list = readAllDietPlans();

    if (list.empty()) {
        cout << "No diet plans found.\n";
        return;
    }

    for (const auto& plan : list) {
        displayDietPlan(plan);
        cout << "-----------------------------------\n";
    }
}

// 3. Search Diet Plan by ID
void DietPlanManager::searchDietPlanByID() const {
    cout << "\n========== SEARCH DIET PLAN ==========\n";

    string id = readText("Enter Diet Plan ID: ");

    DietPlan plan;

    if (findDietPlan(id, plan)) {
        displayDietPlan(plan);
    } else {
        cout << "Diet Plan not found.\n";
    }
}

// 4. Update Diet Plan
void DietPlanManager::updateDietPlan() {
    cout << "\n========== UPDATE DIET PLAN ==========\n";

    string id = readText("Enter Diet Plan ID: ");

    vector<DietPlan> list = readAllDietPlans();
    bool found = false;

    for (auto& plan : list) {
        if (plan.getDietPlanID() == id) {
            found = true;

            displayDietPlan(plan);

            cout << "\nEnter New Information:\n";

            plan.setPlanName(readText("Enter Plan Name: "));
            plan.setGoal(readText("Enter Fitness Goal: "));
            plan.setDurationDays(readPositiveInt("Enter Duration (Days): "));
            plan.setDailyCalorieTarget(readCalories("Enter Daily Calorie Target: "));
            plan.setStartDate(readDate("Enter Start Date (YYYY-MM-DD): "));

            string endDate = readDate("Enter End Date (YYYY-MM-DD): ");

            if (endDate <= plan.getStartDate()) {
                cout << "End date must be after start date.\n";
                return;
            }

            plan.setEndDate(endDate);
            break;
        }
    }

    if (!found) {
        cout << "Diet Plan not found.\n";
        return;
    }

    if (saveAllDietPlans(list)) {
        cout << "Diet Plan updated successfully.\n";
    } else {
        cout << "Error updating Diet Plan.\n";
    }
}

// 5. Delete Diet Plan
void DietPlanManager::deleteDietPlan() {
    cout << "\n========== DELETE DIET PLAN ==========\n";

    string id = readText("Enter Diet Plan ID: ");

    vector<DietPlan> list = readAllDietPlans();
    bool found = false;

    for (const auto& plan : list) {
        if (plan.getDietPlanID() == id) {
            found = true;
            displayDietPlan(plan);
            break;
        }
    }

    if (!found) {
        cout << "Diet Plan not found.\n";
        return;
    }

    char confirm;

    cout << "\nAre you sure you want to delete? (y/n): ";
    cin >> confirm;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (confirm != 'y' && confirm != 'Y') {
        cout << "Delete cancelled.\n";
        return;
    }

    vector<DietPlan> updatedList;

    for (const auto& plan : list) {
        if (plan.getDietPlanID() != id) {
            updatedList.push_back(plan);
        }
    }

    if (saveAllDietPlans(updatedList)) {
        cout << "Diet Plan deleted successfully.\n";
    } else {
        cout << "Error deleting Diet Plan.\n";
    }
}

// 6. Search Diet Plan by Member ID
void DietPlanManager::searchDietPlanByMemberID() const {
    cout << "\n========== SEARCH DIET PLAN BY MEMBER ==========\n";

    string memberID = readText("Enter Member ID: ");

    vector<DietPlan> list = readAllDietPlans();
    bool found = false;

    for (const auto& plan : list) {
        if (plan.getMemberID() == memberID) {
            displayDietPlan(plan);
            found = true;
        }
    }

    if (!found) {
        cout << "No Diet Plan found for this Member.\n";
    }
}

// 7. Assign Diet Plan to Member
void DietPlanManager::assignDietPlanToMember() {
    cout << "\n========== ASSIGN DIET PLAN TO MEMBER ==========\n";

    string memberID = readText("Enter Member ID: ");

    if (!memberExists(memberID)) {
        cout << "Member not found.\n";
        return;
    }

    string planID = readText("Enter Diet Plan ID: ");

    vector<DietPlan> list = readAllDietPlans();
    bool found = false;

    for (auto& plan : list) {
        if (plan.getDietPlanID() == planID) {
            found = true;
            plan.setStatus("Active");
            break;
        }
    }

    if (!found) {
        cout << "Diet Plan not found.\n";
        return;
    }

    for (const auto& plan : list) {
        if (plan.getDietPlanID() == planID && plan.getMemberID() != memberID) {
            cout << "This Diet Plan belongs to another Member.\n";
            return;
        }
    }

    if (saveAllDietPlans(list)) {
        cout << "Diet Plan assigned successfully.\n";
    } else {
        cout << "Error assigning Diet Plan.\n";
    }
}
// 12. Update Meal Completion Status
void DietPlanManager::updateMealCompletionStatus() {
    cout << "\n========== UPDATE MEAL COMPLETION STATUS ==========\n";

    string mealID = readText("Enter Meal ID: ");

    ifstream file(DIET_MEAL_FILE);

    if (!file) {
        cout << "Meal file not found.\n";
        return;
    }

    vector<string> records;
    string line;
    bool found = false;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (fields.size() == 8 && fields[0] == mealID) {
            found = true;

            cout << "\nMeal ID    : " << fields[0] << "\nMember ID  : " << fields[2]
                 << "\nDate       : " << fields[3] << "\nMeal Type  : " << fields[4]
                 << "\nFood       : " << fields[5] << "\nStatus     : " << fields[7] << "\n";

            string status;

            do {
                status = readText("Enter Status (Pending/Completed/Missed): ");

                if (status != "Pending" && status != "Completed" && status != "Missed") {
                    cout << "Invalid status.\n";
                }

            } while (status != "Pending" && status != "Completed" && status != "Missed");

            fields[7] = status;

            line = "";

            for (size_t i = 0; i < fields.size(); i++) {
                if (i > 0) {
                    line += "|";
                }

                line += fields[i];
            }
        }

        records.push_back(line);
    }

    file.close();

    if (!found) {
        cout << "Meal not found.\n";
        return;
    }

    const string tempFile = DIET_MEAL_FILE + ".tmp";
    const string backupFile = DIET_MEAL_FILE + ".bak";

    {
        ofstream output(tempFile);

        if (!output) {
            cout << "Unable to create temporary file.\n";
            return;
        }

        for (const string& record : records) {
            output << record << '\n';
        }

        if (!output) {
            output.close();
            remove(tempFile.c_str());
            cout << "Error writing meal records.\n";
            return;
        }
    }

    if (rename(DIET_MEAL_FILE.c_str(), backupFile.c_str()) != 0) {
        remove(tempFile.c_str());
        cout << "Error creating backup file.\n";
        return;
    }

    if (rename(tempFile.c_str(), DIET_MEAL_FILE.c_str()) != 0) {
        rename(backupFile.c_str(), DIET_MEAL_FILE.c_str());
        remove(tempFile.c_str());
        cout << "Error updating meal file.\n";
        return;
    }

    remove(backupFile.c_str());

    cout << "Meal completion status updated successfully.\n";
}

// 13. Member-wise Nutrition Progress
void DietPlanManager::memberWiseNutritionProgress() const {
    cout << "\n========== MEMBER-WISE NUTRITION PROGRESS ==========\n";

    string memberID = readText("Enter Member ID: ");

    if (!memberExists(memberID)) {
        cout << "Member not found.\n";
        return;
    }

    ifstream file(DIET_PROGRESS_FILE);

    if (!file) {
        cout << "No nutrition progress found.\n";
        return;
    }

    string line;
    double totalCalories = 0;
    int totalRecords = 0;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (fields.size() == 6 && fields[2] == memberID) {
            try {
                totalCalories += stod(fields[4]);
                totalRecords++;
            } catch (...) {
                continue;
            }
        }
    }

    if (totalRecords == 0) {
        cout << "No nutrition progress found for this member.\n";
        return;
    }

    cout << "\nMember ID             : " << memberID << "\nTotal Tracking Days   : " << totalRecords
         << "\nTotal Calories        : " << fixed << setprecision(2) << totalCalories
         << "\nAverage Daily Calories: " << totalCalories / totalRecords << "\n";
}

// 14. Update Diet Plan Status
void DietPlanManager::updateDietPlanStatus() {
    cout << "\n========== UPDATE DIET PLAN STATUS ==========\n";

    string id = readText("Enter Diet Plan ID: ");

    vector<DietPlan> list = readAllDietPlans();

    bool found = false;

    for (auto& plan : list) {
        if (plan.getDietPlanID() == id) {
            found = true;

            displayDietPlan(plan);

            string status;

            do {
                status = readText("Enter New Status (Active/Inactive/Completed): ");

                if (!validPlanStatus(status)) {
                    cout << "Invalid status.\n";
                }

            } while (!validPlanStatus(status));

            plan.setStatus(status);
            break;
        }
    }

    if (!found) {
        cout << "Diet Plan not found.\n";
        return;
    }

    if (saveAllDietPlans(list)) {
        cout << "Diet Plan status updated successfully.\n";
    } else {
        cout << "Error updating Diet Plan status.\n";
    }
}
// 8. Add Meal to Diet Plan
void DietPlanManager::addMealToDietPlan() {
    cout << "\n========== ADD MEAL TO DIET PLAN ==========\n";

    string planID = readText("Enter Diet Plan ID: ");

    DietPlan plan;

    if (!findDietPlan(planID, plan)) {
        cout << "Diet Plan not found.\n";
        return;
    }

    if (plan.getStatus() != "Active") {
        cout << "Cannot add meal to an inactive or completed Diet Plan.\n";
        return;
    }

    string mealDate = readDate("Enter Meal Date (YYYY-MM-DD): ");

    if (mealDate < plan.getStartDate() || mealDate > plan.getEndDate()) {
        cout << "Meal date must be within the Diet Plan duration.\n";
        return;
    }

    string mealTime = readText("Enter Meal Time (e.g. 08:00 AM): ");
    string mealName = readText("Enter Meal Name: ");
    string foodItems = readText("Enter Food Items: ");
    double calories = readCalories("Enter Meal Calories: ");

    string mealID = IDGenerator::generateID("ML");

    ofstream file(DIET_MEAL_FILE, ios::app);

    if (!file) {
        cout << "Unable to open diet meal file.\n";
        return;
    }

    file << mealID << '|' << planID << '|' << mealDate << '|' << mealTime << '|' << mealName << '|'
         << foodItems << '|' << calories << '|' << "Pending" << '\n';

    if (!file) {
        cout << "Error saving meal information.\n";
        return;
    }

    cout << "\nMeal added successfully!\n";
    cout << "Generated Meal ID: " << mealID << '\n';
}
// 9. Daily Meal Schedule
void DietPlanManager::dailyMealSchedule() const {
    cout << "\n========== DAILY MEAL SCHEDULE ==========\n";

    string memberID = readText("Enter Member ID: ");
    string date = readDate("Enter Date (YYYY-MM-DD): ");

    vector<DietPlan> plans = readAllDietPlans();
    vector<string> memberPlanIDs;

    for (const auto& plan : plans) {
        if (plan.getMemberID() == memberID && plan.getStatus() == "Active") {
            memberPlanIDs.push_back(plan.getDietPlanID());
        }
    }

    if (memberPlanIDs.empty()) {
        cout << "No active Diet Plan found for this Member.\n";
        return;
    }

    ifstream file(DIET_MEAL_FILE);

    if (!file) {
        cout << "No meal records found.\n";
        return;
    }

    string line;
    bool found = false;
    double totalCalories = 0;

    cout << "\nMember ID: " << memberID << '\n';
    cout << "Date: " << date << "\n\n";

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (fields.size() != 8) {
            continue;
        }

        bool matchingPlan = false;

        for (const string& id : memberPlanIDs) {
            if (fields[1] == id) {
                matchingPlan = true;
                break;
            }
        }

        if (matchingPlan && fields[2] == date) {
            double calories = 0;

            try {
                calories = stod(fields[6]);
            } catch (...) {
                continue;
            }

            cout << "Meal ID: " << fields[0] << '\n';
            cout << "Time: " << fields[3] << '\n';
            cout << "Meal: " << fields[4] << '\n';
            cout << "Food Items: " << fields[5] << '\n';
            cout << "Calories: " << calories << " kcal\n";
            cout << "Status: " << fields[7] << '\n';
            cout << "-----------------------------------\n";

            totalCalories += calories;
            found = true;
        }
    }

    file.close();

    if (found) {
        cout << "\nTotal Scheduled Calories: " << totalCalories << " kcal\n";
    } else {
        cout << "No meals scheduled for this date.\n";
    }
}
// 10. Weekly Diet Plan
void DietPlanManager::weeklyDietPlan() const {
    cout << "\n========== WEEKLY DIET PLAN ==========\n";

    string memberID = readText("Enter Member ID: ");
    string startDate = readDate("Enter Week Start Date (YYYY-MM-DD): ");

    vector<DietPlan> plans = readAllDietPlans();
    vector<string> memberPlanIDs;

    for (const auto& plan : plans) {
        if (plan.getMemberID() == memberID && plan.getStatus() == "Active") {
            memberPlanIDs.push_back(plan.getDietPlanID());
        }
    }

    if (memberPlanIDs.empty()) {
        cout << "No active Diet Plan found for this Member.\n";
        return;
    }

    ifstream file(DIET_MEAL_FILE);

    if (!file) {
        cout << "No meal records found.\n";
        return;
    }

    cout << "\nMember ID: " << memberID << '\n';
    cout << "Week Starting: " << startDate << "\n\n";

    string line;
    bool found = false;
    double totalCalories = 0;

    for (int day = 0; day < 7; day++) {
        // Date calculation is handled below using calendar-safe logic.
        // This implementation expects YYYY-MM-DD input.
        int year = stoi(startDate.substr(0, 4));
        int month = stoi(startDate.substr(5, 2));
        int date = stoi(startDate.substr(8, 2));

        int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

        bool leapYear = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);

        if (leapYear) {
            daysInMonth[1] = 29;
        }

        int currentYear = year;
        int currentMonth = month;
        int currentDay = date;

        for (int i = 0; i < day; i++) {
            currentDay++;

            if (currentDay > daysInMonth[currentMonth - 1]) {
                currentDay = 1;
                currentMonth++;

                if (currentMonth > 12) {
                    currentMonth = 1;
                    currentYear++;
                    bool leap = (currentYear % 400 == 0) ||
                                (currentYear % 4 == 0 && currentYear % 100 != 0);

                    daysInMonth[1] = leap ? 29 : 28;
                }
            }
        }

        ostringstream dateStream;
        dateStream << setfill('0') << setw(4) << currentYear << '-' << setw(2) << currentMonth
                   << '-' << setw(2) << currentDay;

        string currentDate = dateStream.str();

        cout << "\nDate: " << currentDate << '\n';
        cout << "-----------------------------------\n";

        ifstream mealFile(DIET_MEAL_FILE);
        string mealLine;
        bool dayFound = false;

        while (getline(mealFile, mealLine)) {
            vector<string> fields = splitRecord(mealLine);

            if (fields.size() != 8 || fields[2] != currentDate) {
                continue;
            }

            bool matchingPlan = false;

            for (const string& id : memberPlanIDs) {
                if (fields[1] == id) {
                    matchingPlan = true;
                    break;
                }
            }

            if (!matchingPlan) {
                continue;
            }

            double calories = 0;

            try {
                calories = stod(fields[6]);
            } catch (...) {
                continue;
            }

            cout << fields[3] << " - " << fields[4] << " (" << calories << " kcal)\n";

            cout << "Food: " << fields[5] << '\n';
            cout << "Status: " << fields[7] << '\n';

            totalCalories += calories;
            found = true;
            dayFound = true;
        }

        mealFile.close();

        if (!dayFound) {
            cout << "No meals scheduled.\n";
        }
    }

    file.close();

    cout << "\n===================================\n";

    if (found) {
        cout << "Total Weekly Scheduled Calories: " << totalCalories << " kcal\n";
    } else {
        cout << "No meals found for this week.\n";
    }
}

// 11. Monthly Nutrition Report
void DietPlanManager::monthlyNutritionReport() const {
    cout << "\n========== MONTHLY NUTRITION REPORT ==========\n";

    string memberID = readText("Enter Member ID: ");

    int year, month;

    cout << "Enter Year (YYYY): ";
    while (!(cin >> year) || year < 1900 || year > 9999) {
        cout << "Invalid year. Enter again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Enter Month (1-12): ";
    while (!(cin >> month) || month < 1 || month > 12) {
        cout << "Invalid month. Enter again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ifstream file(DIET_MEAL_FILE);

    if (!file) {
        cout << "No meal records found.\n";
        return;
    }

    string line;
    int totalMeals = 0;
    int completedMeals = 0;
    int skippedMeals = 0;
    double totalCalories = 0;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (fields.size() != 8) {
            continue;
        }

        DietPlan plan;

        if (!findDietPlan(fields[1], plan) || plan.getMemberID() != memberID) {
            continue;
        }

        string mealDate = fields[2];

        if (mealDate.size() != 10) {
            continue;
        }

        try {
            int mealYear = stoi(mealDate.substr(0, 4));
            int mealMonth = stoi(mealDate.substr(5, 2));

            if (mealYear != year || mealMonth != month) {
                continue;
            }

            double calories = stod(fields[6]);

            totalMeals++;
            totalCalories += calories;

            if (fields[7] == "Completed") {
                completedMeals++;
            } else if (fields[7] == "Skipped") {
                skippedMeals++;
            }

        } catch (...) {
            continue;
        }
    }

    file.close();

    cout << "\n========== REPORT SUMMARY ==========\n";
    cout << "Member ID: " << memberID << '\n';
    cout << "Month: " << month << '/' << year << '\n';
    cout << "Total Scheduled Meals: " << totalMeals << '\n';
    cout << "Completed Meals: " << completedMeals << '\n';
    cout << "Skipped Meals: " << skippedMeals << '\n';
    cout << "Pending Meals: " << totalMeals - completedMeals - skippedMeals << '\n';
    cout << "Total Scheduled Calories: " << fixed << setprecision(2) << totalCalories << " kcal\n";

    if (totalMeals > 0) {
        double completionRate = (static_cast<double>(completedMeals) / totalMeals) * 100;

        cout << "Meal Completion Rate: " << setprecision(2) << completionRate << "%\n";
    } else {
        cout << "No meals found for this month.\n";
    }

    cout << "===================================\n";
}
// 12. Calorie Tracking
void DietPlanManager::calorieTracking() const {
    cout << "\n========== CALORIE TRACKING ==========\n";

    string memberID = readText("Enter Member ID: ");

    vector<DietPlan> plans = readAllDietPlans();
    vector<DietPlan> memberPlans;

    for (const auto& plan : plans) {
        if (plan.getMemberID() == memberID && plan.getStatus() == "Active") {
            memberPlans.push_back(plan);
        }
    }

    if (memberPlans.empty()) {
        cout << "No active Diet Plan found for this Member.\n";
        return;
    }

    cout << "\nActive Diet Plans:\n";

    for (const auto& plan : memberPlans) {
        cout << "ID: " << plan.getDietPlanID() << " | Name: " << plan.getPlanName()
             << " | Daily Target: " << plan.getDailyCalorieTarget() << " kcal\n";
    }

    string planID = readText("Enter Diet Plan ID: ");

    DietPlan selectedPlan;
    bool found = false;

    for (const auto& plan : memberPlans) {
        if (plan.getDietPlanID() == planID) {
            selectedPlan = plan;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Invalid Diet Plan ID.\n";
        return;
    }

    string date = readDate("Enter Date (YYYY-MM-DD): ");

    if (date < selectedPlan.getStartDate() || date > selectedPlan.getEndDate()) {
        cout << "Date must be within the Diet Plan duration.\n";
        return;
    }

    double consumedCalories = readCalories("Enter Calories Consumed: ");

    string notes = readText("Enter Nutrition Notes: ");

    string progressID = IDGenerator::generateID("PR");

    ofstream file(DIET_PROGRESS_FILE, ios::app);

    if (!file) {
        cout << "Unable to open nutrition progress file.\n";
        return;
    }

    file << progressID << '|' << planID << '|' << memberID << '|' << date << '|' << consumedCalories
         << '|' << notes << '\n';

    if (!file) {
        cout << "Error saving calorie information.\n";
        return;
    }

    cout << "\nCalorie information saved successfully!\n";
    cout << "Progress ID: " << progressID << '\n';
    cout << "Calories Consumed: " << consumedCalories << " kcal\n";
    cout << "Daily Calorie Target: " << selectedPlan.getDailyCalorieTarget() << " kcal\n";

    double difference = selectedPlan.getDailyCalorieTarget() - consumedCalories;

    if (difference > 0) {
        cout << "Remaining Calories: " << difference << " kcal\n";
    } else if (difference < 0) {
        cout << "Calories Above Target: " << -difference << " kcal\n";
    } else {
        cout << "Daily Calorie Target Achieved!\n";
    }
}