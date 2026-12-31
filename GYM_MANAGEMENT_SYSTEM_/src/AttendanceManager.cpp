
#include "AttendanceManager.h"

#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "Attendance.h"
#include "FileManager.h"
#include "IDGenerator.h"
#include "Validator.h"

using namespace std;

namespace {

const string ATTENDANCE_FILE = "data/attendance.txt";
const string MEMBER_FILE = "data/members.txt";

vector<string> splitAttendanceRecord(const string& line) {
    vector<string> fields;
    string field;
    stringstream ss(line);

    while (getline(ss, field, '|')) {
        fields.push_back(field);
    }

    return fields;
}

bool isValidAttendanceDate(const string& date) {
    if (date.length() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            continue;
        }

        if (!isdigit(static_cast<unsigned char>(date[i]))) {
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

string getCurrentDate() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    char buffer[11];

    strftime(buffer, sizeof(buffer), "%Y-%m-%d", localTime);

    return string(buffer);
}

string getCurrentTime() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    char buffer[6];

    strftime(buffer, sizeof(buffer), "%H:%M", localTime);

    return string(buffer);
}

bool memberExists(const string& memberID) {
    ifstream file(MEMBER_FILE);

    if (!file.is_open()) {
        return false;
    }

    string line;

    while (getline(file, line)) {
        vector<string> fields = splitAttendanceRecord(line);

        if (!fields.empty() && fields[0] == memberID) {
            return true;
        }
    }

    return false;
}

bool attendanceAlreadyMarked(const string& memberID, const string& date) {
    ifstream file(ATTENDANCE_FILE);

    if (!file.is_open()) {
        return false;
    }

    string line;

    while (getline(file, line)) {
        vector<string> fields = splitAttendanceRecord(line);

        if (fields.size() == 5 && fields[1] == memberID && fields[2] == date) {
            return true;
        }
    }

    return false;
}

}  // namespace

// 1. Mark Attendance
void AttendanceManager::markAttendance() {
    cout << "\n===== Mark Member Attendance =====\n";

    string memberID;

    cout << "Enter Member ID: ";
    getline(cin >> ws, memberID);

    if (!memberExists(memberID)) {
        cout << "Member not found!\n";
        return;
    }

    string date = getCurrentDate();

    if (attendanceAlreadyMarked(memberID, date)) {
        cout << "Attendance already marked for today!\n";
        return;
    }

    string attendanceID = IDGenerator::generateID("A");
    string checkInTime = getCurrentTime();

    Attendance attendance(attendanceID, memberID, date, checkInTime, "Present");

    if (FileManager::appendRecord(ATTENDANCE_FILE, attendance.toFileString())) {
        cout << "\nAttendance marked successfully!\n";
        cout << "Attendance ID: " << attendanceID << '\n';
        cout << "Member ID: " << memberID << '\n';
        cout << "Date: " << date << '\n';
        cout << "Check-in Time: " << checkInTime << '\n';
        cout << "Status: Present\n";
    } else {
        cout << "Error saving attendance!\n";
    }
}

// 2. View All Attendance
void AttendanceManager::viewAllAttendance() const {
    cout << "\n===== All Attendance Records =====\n";

    ifstream file(ATTENDANCE_FILE);

    if (!file.is_open()) {
        cout << "Unable to open attendance file!\n";
        return;
    }

    string line;
    bool found = false;

    cout << left << setw(15) << "Attendance ID" << setw(15) << "Member ID" << setw(15) << "Date"
         << setw(15) << "Check-in" << setw(15) << "Status" << '\n';

    cout << string(75, '-') << '\n';

    while (getline(file, line)) {
        vector<string> fields = splitAttendanceRecord(line);

        if (fields.size() != 5) {
            continue;
        }

        found = true;

        cout << left << setw(15) << fields[0] << setw(15) << fields[1] << setw(15) << fields[2]
             << setw(15) << fields[3] << setw(15) << fields[4] << '\n';
    }

    if (!found) {
        cout << "No attendance records found!\n";
    }
}

// 3. Search Attendance by Member ID
void AttendanceManager::searchAttendanceByMemberID() const {
    cout << "\n===== Search Attendance by Member ID =====\n";

    string memberID;

    cout << "Enter Member ID: ";
    getline(cin >> ws, memberID);

    if (!memberExists(memberID)) {
        cout << "Member not found!\n";
        return;
    }

    ifstream file(ATTENDANCE_FILE);

    if (!file.is_open()) {
        cout << "Unable to open attendance file!\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(file, line)) {
        vector<string> fields = splitAttendanceRecord(line);

        if (fields.size() == 5 && fields[1] == memberID) {
            found = true;

            cout << "\nAttendance ID: " << fields[0] << "\nMember ID: " << fields[1]
                 << "\nDate: " << fields[2] << "\nCheck-in Time: " << fields[3]
                 << "\nStatus: " << fields[4] << '\n';
        }
    }

    if (!found) {
        cout << "No attendance records found for this member!\n";
    }
}

// 4. View Attendance by Date
void AttendanceManager::viewAttendanceByDate() const {
    cout << "\n===== View Attendance by Date =====\n";

    string date;

    cout << "Enter Date (YYYY-MM-DD): ";
    getline(cin >> ws, date);

    if (!isValidAttendanceDate(date)) {
        cout << "Invalid date format or date!\n";
        return;
    }

    ifstream file(ATTENDANCE_FILE);

    if (!file.is_open()) {
        cout << "Unable to open attendance file!\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(file, line)) {
        vector<string> fields = splitAttendanceRecord(line);

        if (fields.size() == 5 && fields[2] == date) {
            found = true;

            cout << "\nAttendance ID: " << fields[0] << "\nMember ID: " << fields[1]
                 << "\nDate: " << fields[2] << "\nCheck-in Time: " << fields[3]
                 << "\nStatus: " << fields[4] << '\n';
        }
    }

    if (!found) {
        cout << "No attendance records found for this date!\n";
    }
}

// 5. View Member Attendance History
void AttendanceManager::viewMemberAttendanceHistory() const {
    cout << "\n===== Member Attendance History =====\n";

    string memberID;

    cout << "Enter Member ID: ";
    getline(cin >> ws, memberID);

    if (!memberExists(memberID)) {
        cout << "Member not found!\n";
        return;
    }

    ifstream file(ATTENDANCE_FILE);

    if (!file.is_open()) {
        cout << "Unable to open attendance file!\n";
        return;
    }

    string line;
    int totalAttendance = 0;

    while (getline(file, line)) {
        vector<string> fields = splitAttendanceRecord(line);

        if (fields.size() == 5 && fields[1] == memberID) {
            totalAttendance++;

            cout << "\nAttendance ID: " << fields[0] << "\nDate: " << fields[2]
                 << "\nCheck-in Time: " << fields[3] << "\nStatus: " << fields[4] << '\n';
        }
    }

    cout << "\nTotal Attendance Records: " << totalAttendance << '\n';
}

// 6. Attendance Summary
void AttendanceManager::attendanceSummary() const {
    cout << "\n===== Attendance Summary =====\n";

    ifstream file(ATTENDANCE_FILE);

    if (!file.is_open()) {
        cout << "Unable to open attendance file!\n";
        return;
    }

    string line;
    int totalRecords = 0;
    int totalPresent = 0;

    while (getline(file, line)) {
        vector<string> fields = splitAttendanceRecord(line);

        if (fields.size() != 5) {
            continue;
        }

        totalRecords++;

        if (fields[4] == "Present") {
            totalPresent++;
        }
    }

    cout << "Total Attendance Records: " << totalRecords << '\n';

    cout << "Total Present: " << totalPresent << '\n';
}
