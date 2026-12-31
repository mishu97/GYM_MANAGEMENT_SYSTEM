
#include "MembershipManager.h"

#include <cstdio>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "FileManager.h"
#include "IDGenerator.h"
#include "Membership.h"
#include "Validator.h"

using namespace std;

namespace {

// Read text input
string readMembershipText(const string& prompt) {
    string value;

    while (true) {
        cout << prompt;
        getline(cin, value);

        if (value.empty() || Validator::containsDelimiter(value)) {
            cout << "Input cannot be empty or contain |. Try again.\n";
        } else {
            return value;
        }
    }
}

// Read membership duration
int readDuration() {
    int value;

    while (true) {
        cout << "Duration (months): ";

        if (cin >> value && value >= 1 && value <= 120) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Enter a valid duration (1-120 months).\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Read membership price
double readPlanPrice() {
    double value;

    while (true) {
        cout << "Membership price: ";

        if (cin >> value && Validator::isValidPositiveNumber(value)) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Enter a valid positive price.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Split pipe-separated records
vector<string> splitMembership(const string& line) {
    vector<string> parts;
    string part;
    istringstream stream(line);

    while (getline(stream, part, '|')) {
        parts.push_back(part);
    }

    return parts;
}

// Check leap year
bool isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

// Validate YYYY-MM-DD
bool isValidDate(const string& date) {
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

    int year, month, day;

    try {
        year = stoi(date.substr(0, 4));
        month = stoi(date.substr(5, 2));
        day = stoi(date.substr(8, 2));
    } catch (...) {
        return false;
    }

    if (year < 1900 || month < 1 || month > 12) {
        return false;
    }

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (isLeapYear(year)) {
        daysInMonth[1] = 29;
    }

    return day >= 1 && day <= daysInMonth[month - 1];
}

// Add months to a date
string addMonthsToDate(const string& date, int duration) {
    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    month += duration;

    year += (month - 1) / 12;
    month = ((month - 1) % 12) + 1;

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (isLeapYear(year)) {
        daysInMonth[1] = 29;
    }

    if (day > daysInMonth[month - 1]) {
        day = daysInMonth[month - 1];
    }

    ostringstream result;

    result << setfill('0') << setw(4) << year << "-" << setw(2) << month << "-" << setw(2) << day;

    return result.str();
}

// Get today's date
string getTodayDate() {
    time_t currentTime = time(nullptr);
    tm* currentDate = localtime(&currentTime);

    if (currentDate == nullptr) {
        return "";
    }

    ostringstream result;

    result << setfill('0') << setw(4) << currentDate->tm_year + 1900 << "-" << setw(2)
           << currentDate->tm_mon + 1 << "-" << setw(2) << currentDate->tm_mday;

    return result.str();
}

}  // namespace

// ==========================================
// CREATE MEMBERSHIP PLAN
// ==========================================

void MembershipManager::createPlan() {
    cout << "\n========== CREATE MEMBERSHIP PLAN ==========\n";

    string planName = readMembershipText("Plan Name: ");

    int duration = readDuration();

    double price = readPlanPrice();

    string description = readMembershipText("Description: ");

    string planID = IDGenerator::generateID("P");

    if (planID.empty()) {
        cout << "Could not generate Plan ID.\n";
        return;
    }

    Membership plan(planID, planName, duration, price, description);

    if (FileManager::appendRecord("data/membership_plans.txt", plan.toFileString())) {
        cout << "\nMembership Plan created successfully!\n";
        cout << "Generated Plan ID: " << planID << '\n';

    } else {
        cout << "Error: Could not save membership plan.\n";
    }
}

// ==========================================
// VIEW ALL MEMBERSHIP PLANS
// ==========================================

void MembershipManager::viewPlans() const {
    cout << "\n========== ALL MEMBERSHIP PLANS ==========\n";

    const auto records = FileManager::readRecords("data/membership_plans.txt");

    if (records.empty()) {
        cout << "No membership plans found.\n";
        return;
    }

    for (const auto& record : records) {
        const auto p = splitMembership(record);

        if (p.size() != 5) {
            cout << "Skipping invalid record: " << record << '\n';
            continue;
        }

        cout << "\nPlan ID     : " << p[0] << "\nPlan Name   : " << p[1]
             << "\nDuration    : " << p[2] << " months"
             << "\nPrice       : " << p[3] << "\nDescription : " << p[4] << '\n';
    }
}

// ==========================================
// SEARCH MEMBERSHIP PLAN
// ==========================================

void MembershipManager::searchPlan() const {
    cout << "\n========== SEARCH MEMBERSHIP PLAN ==========\n";

    string searchID;

    cout << "Enter Membership Plan ID: ";
    getline(cin, searchID);

    const auto records = FileManager::readRecords("data/membership_plans.txt");

    bool found = false;

    for (const auto& record : records) {
        const auto p = splitMembership(record);

        if (p.size() != 5) {
            continue;
        }

        if (p[0] == searchID) {
            cout << "\nMembership Plan Found!\n";

            cout << "\nPlan ID     : " << p[0] << "\nPlan Name   : " << p[1]
                 << "\nDuration    : " << p[2] << " months"
                 << "\nPrice       : " << p[3] << "\nDescription : " << p[4] << '\n';

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nMembership Plan not found!\n";
    }
}

// ==========================================
// ASSIGN MEMBERSHIP TO MEMBER
// ==========================================

void MembershipManager::assignMembership() {
    cout << "\n========== ASSIGN MEMBERSHIP ==========\n";

    string memberID;
    string planID;

    cout << "Enter Member ID: ";
    getline(cin, memberID);

    // Verify Member
    const auto memberRecords = FileManager::readRecords("data/members.txt");

    bool memberFound = false;

    for (const auto& record : memberRecords) {
        const auto p = splitMembership(record);

        if (p.size() == 8 && p[0] == memberID) {
            memberFound = true;
            break;
        }
    }

    if (!memberFound) {
        cout << "Member not found!\n";
        return;
    }

    // Select Membership Plan
    cout << "\nEnter Membership Plan ID: ";
    getline(cin, planID);

    const auto planRecords = FileManager::readRecords("data/membership_plans.txt");

    bool planFound = false;
    int duration = 0;

    for (const auto& record : planRecords) {
        const auto p = splitMembership(record);

        if (p.size() == 5 && p[0] == planID) {
            try {
                duration = stoi(p[2]);
            } catch (...) {
                cout << "Invalid membership duration in plan file.\n";
                return;
            }

            if (duration < 1 || duration > 120) {
                cout << "Invalid membership duration.\n";
                return;
            }

            planFound = true;
            break;
        }
    }

    if (!planFound) {
        cout << "Membership Plan not found!\n";
        return;
    }

    // Start Date
    string startDate;

    cout << "\nEnter Start Date (YYYY-MM-DD): ";
    getline(cin, startDate);

    if (!isValidDate(startDate)) {
        cout << "Invalid date! Use a valid YYYY-MM-DD date.\n";
        return;
    }

    string endDate = addMonthsToDate(startDate, duration);

    string membershipID = IDGenerator::generateID("MS");

    if (membershipID.empty()) {
        cout << "Could not generate Membership ID.\n";
        return;
    }

    string record = membershipID + "|" + memberID + "|" + planID + "|" + startDate + "|" + endDate +
                    "|" + "Active";

    if (FileManager::appendRecord("data/member_memberships.txt", record)) {
        cout << "\nMembership assigned successfully!\n";
        cout << "Membership ID : " << membershipID << '\n';
        cout << "Member ID     : " << memberID << '\n';
        cout << "Plan ID       : " << planID << '\n';
        cout << "Start Date    : " << startDate << '\n';
        cout << "End Date      : " << endDate << '\n';
        cout << "Status        : Active\n";

    } else {
        cout << "Error saving membership information.\n";
    }
}

// ==========================================
// VIEW MEMBER MEMBERSHIP
// ==========================================

void MembershipManager::viewMemberMembership() const {
    cout << "\n========== MEMBER MEMBERSHIP DETAILS ==========\n";

    string memberID;

    cout << "Enter Member ID: ";
    getline(cin, memberID);

    const auto records = FileManager::readRecords("data/member_memberships.txt");

    bool found = false;

    for (const auto& record : records) {
        const auto p = splitMembership(record);

        if (p.size() != 6) {
            continue;
        }

        if (p[1] == memberID) {
            cout << "\nMembership Found!\n";

            cout << "\nMembership ID : " << p[0] << "\nMember ID     : " << p[1]
                 << "\nPlan ID       : " << p[2] << "\nStart Date    : " << p[3]
                 << "\nEnd Date      : " << p[4] << "\nStatus        : " << p[5] << '\n';

            found = true;
        }
    }

    if (!found) {
        cout << "\nNo membership found for this Member ID.\n";
    }
}

// ==========================================
// RENEW MEMBERSHIP
// ==========================================

void MembershipManager::renewMembership() {
    cout << "\n========== RENEW MEMBERSHIP ==========\n";

    string membershipID;

    cout << "Enter Membership ID: ";
    getline(cin, membershipID);

    const string originalFile = "data/member_memberships.txt";
    const string tempFile = "data/memberships_renew_temp.txt";
    const string backupFile = "data/memberships_renew_backup.txt";

    const auto records = FileManager::readRecords(originalFile);

    vector<string> updatedRecords;
    bool found = false;

    for (const auto& record : records) {
        auto p = splitMembership(record);

        if (p.size() != 6 || p[0] != membershipID) {
            updatedRecords.push_back(record);
            continue;
        }

        found = true;

        cout << "\nMembership Found!\n";
        cout << "Member ID : " << p[1] << '\n';
        cout << "Plan ID   : " << p[2] << '\n';
        cout << "Start Date: " << p[3] << '\n';
        cout << "Old End   : " << p[4] << '\n';
        cout << "Status    : " << p[5] << '\n';

        // Find Plan Duration
        const auto planRecords = FileManager::readRecords("data/membership_plans.txt");

        int duration = 0;
        bool planFound = false;

        for (const auto& planRecord : planRecords) {
            const auto plan = splitMembership(planRecord);

            if (plan.size() == 5 && plan[0] == p[2]) {
                try {
                    duration = stoi(plan[2]);
                } catch (...) {
                    duration = 0;
                }

                if (duration >= 1 && duration <= 120) {
                    planFound = true;
                }

                break;
            }
        }

        if (!planFound) {
            cout << "Membership plan not found or invalid duration.\n";
            return;
        }

        // Renewal Start Date
        string startDate;

        cout << "\nEnter Renewal Start Date (YYYY-MM-DD): ";
        getline(cin, startDate);

        if (!isValidDate(startDate)) {
            cout << "Invalid date! Use a valid YYYY-MM-DD date.\n";
            return;
        }

        string endDate = addMonthsToDate(startDate, duration);

        p[3] = startDate;
        p[4] = endDate;
        p[5] = "Active";

        string updatedRecord;

        for (size_t i = 0; i < p.size(); i++) {
            if (i > 0) {
                updatedRecord += "|";
            }

            updatedRecord += p[i];
        }

        updatedRecords.push_back(updatedRecord);

        cout << "\nRenewal information prepared successfully!\n";
        cout << "New Start Date: " << startDate << '\n';
        cout << "New End Date  : " << endDate << '\n';
        cout << "New Status    : Active\n";
    }

    if (!found) {
        cout << "\nMembership not found!\n";
        return;
    }

    // Create temporary file
    remove(tempFile.c_str());

    ofstream out(tempFile, ios::out | ios::trunc);

    if (!out) {
        cout << "Error creating temporary file.\n";
        return;
    }

    for (const auto& record : updatedRecords) {
        out << record << '\n';
    }

    out.close();

    if (!out) {
        remove(tempFile.c_str());
        cout << "Error writing temporary file.\n";
        return;
    }

    // Backup original file
    remove(backupFile.c_str());

    if (rename(originalFile.c_str(), backupFile.c_str()) != 0) {
        remove(tempFile.c_str());
        cout << "Error creating backup. Original data preserved.\n";
        return;
    }

    // Replace original file
    if (rename(tempFile.c_str(), originalFile.c_str()) == 0) {
        remove(backupFile.c_str());

        cout << "\nMembership renewed successfully!\n";

    } else {
        if (rename(backupFile.c_str(), originalFile.c_str()) == 0) {
            cout << "Error replacing file. Original data restored.\n";
        } else {
            cout << "CRITICAL ERROR: Data preserved in memberships_renew_backup.txt.\n";
        }

        remove(tempFile.c_str());
    }
}

// ==========================================
// CHECK EXPIRED MEMBERSHIPS
// ==========================================

void MembershipManager::checkExpiredMemberships() const {
    cout << "\n========== MEMBERSHIP EXPIRY CHECK ==========\n";

    const auto records = FileManager::readRecords("data/member_memberships.txt");

    if (records.empty()) {
        cout << "No membership records found.\n";
        return;
    }

    string todayDate = getTodayDate();

    if (todayDate.empty()) {
        cout << "Could not determine today's date.\n";
        return;
    }

    int expiredCount = 0;
    int activeCount = 0;

    const string originalFile = "data/member_memberships.txt";
    const string tempFile = "data/memberships_expiry_temp.txt";
    const string backupFile = "data/memberships_expiry_backup.txt";

    vector<string> updatedRecords;

    for (const auto& record : records) {
        auto p = splitMembership(record);

        if (p.size() != 6) {
            cout << "\nSkipping invalid record: " << record << '\n';
            updatedRecords.push_back(record);
            continue;
        }

        if (p[5] == "Active" && isValidDate(p[4]) && p[4] < todayDate) {
            p[5] = "Expired";
            expiredCount++;
        }

        if (p[5] == "Active") {
            activeCount++;
        }

        string updatedRecord;

        for (size_t i = 0; i < p.size(); i++) {
            if (i > 0) {
                updatedRecord += "|";
            }

            updatedRecord += p[i];
        }

        updatedRecords.push_back(updatedRecord);

        cout << "\nMembership ID : " << p[0] << "\nMember ID     : " << p[1]
             << "\nPlan ID       : " << p[2] << "\nStart Date    : " << p[3]
             << "\nEnd Date      : " << p[4] << "\nStatus        : " << p[5] << '\n';
    }

    cout << "\n-----------------------------------\n";
    cout << "Today's Date       : " << todayDate << '\n';
    cout << "Expired Memberships: " << expiredCount << '\n';
    cout << "Active Memberships : " << activeCount << '\n';

    if (expiredCount == 0) {
        cout << "\nNo membership status changes required.\n";
        return;
    }

    // Create temporary file
    remove(tempFile.c_str());

    ofstream out(tempFile, ios::out | ios::trunc);

    if (!out) {
        cout << "Error creating temporary file.\n";
        return;
    }

    for (const auto& record : updatedRecords) {
        out << record << '\n';
    }

    out.close();

    if (!out) {
        remove(tempFile.c_str());
        cout << "Error writing temporary file.\n";
        return;
    }

    // Backup original file
    remove(backupFile.c_str());

    if (rename(originalFile.c_str(), backupFile.c_str()) != 0) {
        remove(tempFile.c_str());
        cout << "Error creating backup. Original data preserved.\n";
        return;
    }

    // Replace original file
    if (rename(tempFile.c_str(), originalFile.c_str()) == 0) {
        remove(backupFile.c_str());

        cout << "\nExpired membership statuses updated successfully!\n";

    } else {
        if (rename(backupFile.c_str(), originalFile.c_str()) == 0) {
            cout << "Error replacing file. Original data restored.\n";
        } else {
            cout << "CRITICAL ERROR: Data preserved in memberships_expiry_backup.txt.\n";
        }

        remove(tempFile.c_str());
    }
}
