
#include "WorkoutScheduleManager.h"

#include <cstdio>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "IDGenerator.h"
#include "WorkoutSchedule.h"

using namespace std;

namespace {

const string SCHEDULE_FILE = "data/workout_schedules.txt";
const string MEMBER_FILE = "data/members.txt";
const string TRAINER_FILE = "data/trainers.txt";

// Split a record using |
vector<string> splitRecord(const string& line) {
    vector<string> fields;
    string field;
    stringstream ss(line);

    while (getline(ss, field, '|')) {
        fields.push_back(field);
    }

    return fields;
}

// Read both old 9-field and new 10-field records.
// Old records automatically get Pending status.
bool parseSchedule(const string& line, vector<string>& fields) {
    fields = splitRecord(line);

    if (fields.size() == 9) {
        fields.push_back("Pending");
    }

    return fields.size() == 10;
}

string joinFields(const vector<string>& fields) {
    string result;

    for (size_t i = 0; i < fields.size(); i++) {
        if (i > 0)
            result += "|";
        result += fields[i];
    }

    return result;
}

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

bool trainerExists(const string& id) {
    ifstream file(TRAINER_FILE);
    string line;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (!fields.empty() && fields[0] == id) {
            return true;
        }
    }

    return false;
}

string readText(const string& prompt) {
    string value;

    while (true) {
        cout << prompt;
        getline(cin, value);

        if (value.empty()) {
            cout << "This field cannot be empty.\n";
        } else if (value.find('|') != string::npos) {
            cout << "The | character is not allowed.\n";
        } else {
            return value;
        }
    }
}

bool validDate(const string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }

    int year, month, day;
    char dash1, dash2;

    stringstream ss(date);

    if (!(ss >> year >> dash1 >> month >> dash2 >> day)) {
        return false;
    }

    if (dash1 != '-' || dash2 != '-')
        return false;
    if (year < 1 || month < 1 || month > 12)
        return false;

    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    bool leap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);

    if (leap)
        days[1] = 29;

    return day >= 1 && day <= days[month - 1];
}

bool validTime(const string& timeValue) {
    if (timeValue.size() != 5 || timeValue[2] != ':') {
        return false;
    }

    int hour, minute;
    char colon;

    stringstream ss(timeValue);

    if (!(ss >> hour >> colon >> minute))
        return false;

    return colon == ':' && hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59;
}

int timeToMinutes(const string& value) {
    int hour = stoi(value.substr(0, 2));
    int minute = stoi(value.substr(3, 2));

    return hour * 60 + minute;
}

bool timesOverlap(const string& start1, const string& end1, const string& start2,
                  const string& end2) {
    return timeToMinutes(start1) < timeToMinutes(end2) &&
           timeToMinutes(start2) < timeToMinutes(end1);
}

void displaySchedule(const vector<string>& f) {
    cout << "\nSchedule ID : " << f[0] << "\nMember ID   : " << f[1] << "\nTrainer ID  : " << f[2]
         << "\nWorkout     : " << f[3] << "\nWorkout Type: " << f[4] << "\nDate        : " << f[5]
         << "\nStart Time  : " << f[6] << "\nEnd Time    : " << f[7] << "\nInstructions: " << f[8]
         << "\nStatus      : " << f[9] << "\n";
}

vector<string> readAllRecords() {
    vector<string> records;
    ifstream file(SCHEDULE_FILE);
    string line;

    while (getline(file, line)) {
        vector<string> fields;

        if (!line.empty() && parseSchedule(line, fields)) {
            records.push_back(joinFields(fields));
        }
    }

    return records;
}

bool replaceScheduleFile(const vector<string>& records) {
    const string tempFile = SCHEDULE_FILE + ".tmp";
    const string backupFile = SCHEDULE_FILE + ".bak";

    {
        ofstream out(tempFile);

        if (!out) {
            cout << "Unable to create temporary file.\n";
            return false;
        }

        for (const string& record : records) {
            out << record << '\n';
        }

        if (!out) {
            cout << "Error writing temporary file.\n";
            out.close();
            remove(tempFile.c_str());
            return false;
        }
    }

    remove(backupFile.c_str());

    ifstream check(SCHEDULE_FILE);
    bool hadOriginal = check.good();
    check.close();

    if (hadOriginal) {
        if (rename(SCHEDULE_FILE.c_str(), backupFile.c_str()) != 0) {
            cout << "Could not create backup file.\n";
            remove(tempFile.c_str());
            return false;
        }
    }

    if (rename(tempFile.c_str(), SCHEDULE_FILE.c_str()) != 0) {
        cout << "Could not replace schedule file.\n";

        if (hadOriginal) {
            rename(backupFile.c_str(), SCHEDULE_FILE.c_str());
        }

        remove(tempFile.c_str());
        return false;
    }

    if (hadOriginal) {
        remove(backupFile.c_str());
    }

    return true;
}

// Check whether a proposed schedule conflicts with another schedule.
// The schedule being updated can be excluded using its ID.
bool hasConflict(const string& memberID, const string& trainerID, const string& date,
                 const string& start, const string& end, const string& excludedID = "") {
    vector<string> records = readAllRecords();

    for (const string& record : records) {
        vector<string> f;

        if (!parseSchedule(record, f))
            continue;
        if (f[0] == excludedID)
            continue;
        if (f[5] != date)
            continue;

        if (timesOverlap(start, end, f[6], f[7])) {
            if (f[1] == memberID) {
                cout << "Conflict: This member already has a "
                     << "workout during this time.\n";
                displaySchedule(f);
                return true;
            }

            if (f[2] == trainerID) {
                cout << "Conflict: This trainer already has a "
                     << "workout during this time.\n";
                displaySchedule(f);
                return true;
            }
        }
    }

    return false;
}

bool readScheduleDetails(string& memberID, string& trainerID, string& workoutName,
                         string& workoutType, string& date, string& start, string& end,
                         string& instructions) {
    memberID = readText("Enter Member ID: ");

    if (!memberExists(memberID)) {
        cout << "Member not found!\n";
        return false;
    }

    trainerID = readText("Enter Trainer ID: ");

    if (!trainerExists(trainerID)) {
        cout << "Trainer not found!\n";
        return false;
    }

    workoutName = readText("Enter Workout Name: ");
    workoutType = readText("Enter Workout Type: ");

    while (true) {
        date = readText("Enter Workout Date (YYYY-MM-DD): ");

        if (validDate(date))
            break;

        cout << "Invalid date. Try again.\n";
    }

    while (true) {
        start = readText("Enter Start Time (HH:MM): ");

        if (validTime(start))
            break;

        cout << "Invalid start time.\n";
    }

    while (true) {
        end = readText("Enter End Time (HH:MM): ");

        if (validTime(end) && timeToMinutes(end) > timeToMinutes(start)) {
            break;
        }

        cout << "End time must be later than start time.\n";
    }

    instructions = readText("Enter Instructions: ");

    return true;
}

string addDays(const string& date, int numberOfDays) {
    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    tm dateInfo = {};
    dateInfo.tm_year = year - 1900;
    dateInfo.tm_mon = month - 1;
    dateInfo.tm_mday = day + numberOfDays;
    dateInfo.tm_hour = 12;
    dateInfo.tm_isdst = -1;

    mktime(&dateInfo);

    stringstream ss;
    ss << put_time(&dateInfo, "%Y-%m-%d");

    return ss.str();
}

}  // namespace

// 1. Create Workout Schedule
void WorkoutScheduleManager::createWorkoutSchedule() {
    cout << "\n========== CREATE WORKOUT SCHEDULE ==========\n";

    string memberID, trainerID, name, type;
    string date, start, end, instructions;

    if (!readScheduleDetails(memberID, trainerID, name, type, date, start, end, instructions))
        return;

    if (hasConflict(memberID, trainerID, date, start, end)) {
        cout << "Schedule creation cancelled due to conflict.\n";
        return;
    }

    string id = IDGenerator::generateID("WS");

    WorkoutSchedule schedule(id, memberID, trainerID, name, type, date, start, end, instructions);

    ofstream file(SCHEDULE_FILE, ios::app);

    if (!file) {
        cout << "Unable to open schedule file.\n";
        return;
    }

    file << schedule.toFileString() << '\n';

    if (file) {
        cout << "Workout schedule created successfully!\n";
        cout << "Schedule ID: " << id << '\n';
    } else {
        cout << "Error saving schedule.\n";
    }
}

// 2. View All Workout Schedules
void WorkoutScheduleManager::viewAllWorkoutSchedules() const {
    cout << "\n========== ALL WORKOUT SCHEDULES ==========\n";

    vector<string> records = readAllRecords();

    if (records.empty()) {
        cout << "No workout schedules found.\n";
        return;
    }

    for (const string& record : records) {
        vector<string> f;
        if (parseSchedule(record, f))
            displaySchedule(f);
    }
}

// 3. Search by Member ID
void WorkoutScheduleManager::searchScheduleByMemberID() const {
    string id = readText("Enter Member ID: ");

    if (!memberExists(id)) {
        cout << "Member not found!\n";
        return;
    }

    vector<string> records = readAllRecords();
    bool found = false;

    for (const string& record : records) {
        vector<string> f;

        if (parseSchedule(record, f) && f[1] == id) {
            displaySchedule(f);
            found = true;
        }
    }

    if (!found)
        cout << "No schedules found for this member.\n";
}

// 4. Search by Trainer ID
void WorkoutScheduleManager::searchScheduleByTrainerID() const {
    string id = readText("Enter Trainer ID: ");

    if (!trainerExists(id)) {
        cout << "Trainer not found!\n";
        return;
    }

    vector<string> records = readAllRecords();
    bool found = false;

    for (const string& record : records) {
        vector<string> f;

        if (parseSchedule(record, f) && f[2] == id) {
            displaySchedule(f);
            found = true;
        }
    }

    if (!found)
        cout << "No schedules found for this trainer.\n";
}

// 5. Update Workout Schedule
void WorkoutScheduleManager::updateWorkoutSchedule() {
    string id = readText("Enter Schedule ID to update: ");

    vector<string> records = readAllRecords();
    bool found = false;

    for (string& record : records) {
        vector<string> f;

        if (parseSchedule(record, f) && f[0] == id) {
            found = true;

            cout << "\nCurrent Schedule:\n";
            displaySchedule(f);

            string memberID, trainerID, name, type;
            string date, start, end, instructions;

            cout << "\nEnter new details:\n";

            if (!readScheduleDetails(memberID, trainerID, name, type, date, start, end,
                                     instructions))
                return;

            if (hasConflict(memberID, trainerID, date, start, end, id)) {
                cout << "Update cancelled due to conflict.\n";
                return;
            }

            WorkoutSchedule updated(id, memberID, trainerID, name, type, date, start, end,
                                    instructions, f[9]);

            record = updated.toFileString();
            break;
        }
    }

    if (!found) {
        cout << "Schedule not found!\n";
        return;
    }

    if (replaceScheduleFile(records)) {
        cout << "Workout schedule updated successfully!\n";
    }
}

// 6. Delete Workout Schedule
void WorkoutScheduleManager::deleteWorkoutSchedule() {
    string id = readText("Enter Schedule ID to delete: ");

    vector<string> records = readAllRecords();
    vector<string> updated;
    bool found = false;

    for (const string& record : records) {
        vector<string> f;

        if (parseSchedule(record, f) && f[0] == id) {
            found = true;
        } else {
            updated.push_back(record);
        }
    }

    if (!found) {
        cout << "Schedule not found!\n";
        return;
    }

    char confirm;
    cout << "Are you sure you want to delete? (y/n): ";
    cin >> confirm;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (confirm != 'y' && confirm != 'Y') {
        cout << "Deletion cancelled.\n";
        return;
    }

    if (replaceScheduleFile(updated)) {
        cout << "Schedule deleted successfully!\n";
    }
}

// 7. View Member Workout Plan
void WorkoutScheduleManager::viewMemberWorkoutPlan() const {
    string id = readText("Enter Member ID: ");

    if (!memberExists(id)) {
        cout << "Member not found!\n";
        return;
    }

    vector<string> records = readAllRecords();
    bool found = false;

    for (const string& record : records) {
        vector<string> f;

        if (parseSchedule(record, f) && f[1] == id) {
            displaySchedule(f);
            found = true;
        }
    }

    if (!found)
        cout << "No workout plan found.\n";
}

// 8. Daily Workout Schedule
void WorkoutScheduleManager::dailyWorkoutSchedule() const {
    string date = readText("Enter Date (YYYY-MM-DD): ");

    if (!validDate(date)) {
        cout << "Invalid date.\n";
        return;
    }

    vector<string> records = readAllRecords();
    bool found = false;

    cout << "\n========== DAILY WORKOUT SCHEDULE ==========\n";

    for (const string& record : records) {
        vector<string> f;

        if (parseSchedule(record, f) && f[5] == date) {
            displaySchedule(f);
            found = true;
        }
    }

    if (!found)
        cout << "No workouts scheduled on this date.\n";
}

// 9. Weekly Workout Plan
void WorkoutScheduleManager::weeklyWorkoutPlan() const {
    string memberID = readText("Enter Member ID: ");

    if (!memberExists(memberID)) {
        cout << "Member not found!\n";
        return;
    }

    string date = readText("Enter any date of the week (YYYY-MM-DD): ");

    if (!validDate(date)) {
        cout << "Invalid date.\n";
        return;
    }

    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    tm info = {};
    info.tm_year = year - 1900;
    info.tm_mon = month - 1;
    info.tm_mday = day;
    info.tm_hour = 12;
    info.tm_isdst = -1;

    mktime(&info);

    // Convert Sunday=0 to Monday-based offset.
    int mondayOffset = (info.tm_wday + 6) % 7;

    string monday = addDays(date, -mondayOffset);
    string sunday = addDays(monday, 6);

    cout << "\nWeekly Plan: " << monday << " to " << sunday << '\n';

    vector<string> records = readAllRecords();
    bool found = false;

    for (const string& record : records) {
        vector<string> f;

        if (parseSchedule(record, f) && f[1] == memberID && f[5] >= monday && f[5] <= sunday) {
            displaySchedule(f);
            found = true;
        }
    }

    if (!found)
        cout << "No workout found for this week.\n";
}

// 10. Monthly Workout Report
void WorkoutScheduleManager::monthlyWorkoutReport() const {
    string month = readText("Enter Month (YYYY-MM): ");

    if (month.size() != 7 || month[4] != '-' ||
        month.substr(0, 4).find_first_not_of("0123456789") != string::npos ||
        month.substr(5, 2).find_first_not_of("0123456789") != string::npos) {
        cout << "Invalid month format. Use YYYY-MM.\n";
        return;
    }

    int monthNumber = stoi(month.substr(5, 2));

    if (monthNumber < 1 || monthNumber > 12) {
        cout << "Invalid month.\n";
        return;
    }

    int total = 0;
    int completed = 0;
    int pending = 0;
    int missed = 0;

    vector<string> records = readAllRecords();

    for (const string& record : records) {
        vector<string> f;

        if (parseSchedule(record, f) && f[5].substr(0, 7) == month) {
            displaySchedule(f);
            total++;

            if (f[9] == "Completed")
                completed++;
            else if (f[9] == "Missed")
                missed++;
            else
                pending++;
        }
    }

    cout << "\n========== MONTHLY WORKOUT REPORT ==========\n"
         << "Month          : " << month << '\n'
         << "Total Workouts : " << total << '\n'
         << "Completed      : " << completed << '\n'
         << "Pending        : " << pending << '\n'
         << "Missed         : " << missed << '\n';
}

// 11. Trainer-wise Schedule Report
void WorkoutScheduleManager::trainerWiseScheduleReport() const {
    string id = readText("Enter Trainer ID: ");

    if (!trainerExists(id)) {
        cout << "Trainer not found!\n";
        return;
    }

    vector<string> records = readAllRecords();
    int total = 0;

    cout << "\n========== TRAINER-WISE REPORT ==========\n";

    for (const string& record : records) {
        vector<string> f;

        if (parseSchedule(record, f) && f[2] == id) {
            displaySchedule(f);
            total++;
        }
    }

    cout << "\nTotal schedules for trainer: " << total << '\n';
}

// 12. Member-wise Workout Progress
void WorkoutScheduleManager::memberWiseWorkoutProgress() const {
    string id = readText("Enter Member ID: ");

    if (!memberExists(id)) {
        cout << "Member not found!\n";
        return;
    }

    int total = 0;
    int completed = 0;
    int pending = 0;
    int missed = 0;

    vector<string> records = readAllRecords();

    for (const string& record : records) {
        vector<string> f;

        if (parseSchedule(record, f) && f[1] == id) {
            total++;

            if (f[9] == "Completed")
                completed++;
            else if (f[9] == "Missed")
                missed++;
            else
                pending++;
        }
    }

    cout << "\n========== MEMBER WORKOUT PROGRESS ==========\n"
         << "Member ID       : " << id << '\n'
         << "Total Workouts  : " << total << '\n'
         << "Completed       : " << completed << '\n'
         << "Pending         : " << pending << '\n'
         << "Missed          : " << missed << '\n';

    if (total > 0) {
        double percentage = (static_cast<double>(completed) / total) * 100.0;

        cout << fixed << setprecision(2) << "Completion Rate : " << percentage << "%\n";
    }
}

// 13. Schedule Conflict Checking
void WorkoutScheduleManager::checkScheduleConflict() const {
    string id = readText("Enter Schedule ID to check: ");

    vector<string> records = readAllRecords();
    vector<string> target;
    bool found = false;

    for (const string& record : records) {
        vector<string> f;

        if (parseSchedule(record, f) && f[0] == id) {
            target = f;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Schedule not found!\n";
        return;
    }

    bool conflict = hasConflict(target[1], target[2], target[5], target[6], target[7], target[0]);

    if (!conflict) {
        cout << "No schedule conflict found.\n";
    }
}

// 14. Update Workout Completion Status
void WorkoutScheduleManager::updateWorkoutCompletionStatus() {
    string id = readText("Enter Schedule ID: ");

    vector<string> records = readAllRecords();
    bool found = false;

    for (string& record : records) {
        vector<string> f;

        if (parseSchedule(record, f) && f[0] == id) {
            found = true;

            cout << "\nCurrent Status: " << f[9] << '\n';
            cout << "1. Pending\n"
                 << "2. Completed\n"
                 << "3. Missed\n";

            int choice;

            while (true) {
                cout << "Choose new status: ";

                if (cin >> choice && choice >= 1 && choice <= 3) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }

                cout << "Invalid choice. Enter 1, 2 or 3.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            if (choice == 1)
                f[9] = "Pending";
            else if (choice == 2)
                f[9] = "Completed";
            else
                f[9] = "Missed";

            record = joinFields(f);
            break;
        }
    }

    if (!found) {
        cout << "Schedule not found!\n";
        return;
    }

    if (replaceScheduleFile(records)) {
        cout << "Workout completion status updated successfully!\n";
    }
}
