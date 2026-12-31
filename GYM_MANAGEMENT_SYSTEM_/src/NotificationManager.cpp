#include "NotificationManager.h"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

namespace {

const string FILE_PATH = "data/notifications.txt";

vector<string> splitRecord(const string& line) {
    vector<string> fields;
    string field;
    stringstream ss(line);

    while (getline(ss, field, '|')) {
        fields.push_back(field);
    }

    return fields;
}

string readText(const string& prompt) {
    string value;

    cout << prompt;
    getline(cin, value);

    return value;
}

string generateNotificationID() {
    ifstream file(FILE_PATH);

    int highestID = 0;
    string line;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (!fields.empty() && fields[0].size() > 1 && fields[0][0] == 'N') {
            try {
                int id = stoi(fields[0].substr(1));

                if (id > highestID) {
                    highestID = id;
                }
            } catch (...) {
                continue;
            }
        }
    }

    stringstream ss;
    ss << "N" << setw(4) << setfill('0') << highestID + 1;

    return ss.str();
}

bool notificationExists(const string& id) {
    ifstream file(FILE_PATH);
    string line;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (!fields.empty() && fields[0] == id) {
            return true;
        }
    }

    return false;
}

bool saveNotification(const string& memberID, const string& title, const string& message,
                      const string& date, const string& type) {
    ofstream file(FILE_PATH, ios::app);

    if (!file.is_open()) {
        cout << "Error opening notification file!\n";
        return false;
    }

    string id = generateNotificationID();

    file << id << "|" << memberID << "|" << title << "|" << message << "|" << date << "|" << type
         << "|"
         << "Pending\n";

    if (!file) {
        cout << "Error saving notification!\n";
        return false;
    }

    cout << "\nNotification created successfully!\n";
    cout << "Notification ID: " << id << "\n";

    return true;
}

void printNotification(const vector<string>& fields) {
    if (fields.size() != 7) {
        cout << "Invalid notification record.\n";
        return;
    }

    cout << "\nNotification ID : " << fields[0];
    cout << "\nMember ID       : " << fields[1];
    cout << "\nTitle           : " << fields[2];
    cout << "\nMessage         : " << fields[3];
    cout << "\nDate            : " << fields[4];
    cout << "\nType            : " << fields[5];
    cout << "\nStatus          : " << fields[6];
    cout << "\n----------------------------------------\n";
}

void createReminder(const string& type) {
    cout << "\n--- " << type << " ---\n";

    string memberID = readText("Enter Member ID: ");
    string date = readText("Enter Notification Date (DD-MM-YYYY): ");

    string title;
    string message;

    if (type == "Membership Expiry") {
        title = "Membership Expiry Reminder";
        message = "Your gym membership is nearing expiry. Please renew it.";
    } else if (type == "Payment Due") {
        title = "Payment Due Reminder";
        message = "Your gym payment is due. Please clear your outstanding payment.";
    } else if (type == "Attendance") {
        title = "Attendance Reminder";
        message = "Please maintain your regular gym attendance.";
    } else if (type == "Workout") {
        title = "Workout Reminder";
        message = "Remember to follow your assigned workout schedule.";
    } else {
        title = "Diet Plan Reminder";
        message = "Please follow your assigned diet plan regularly.";
    }

    if (memberID.empty() || date.empty()) {
        cout << "Member ID and date cannot be empty!\n";
        return;
    }

    saveNotification(memberID, title, message, date, type);
}

bool replaceNotificationFile(const vector<vector<string>>& records) {
    const string tempFile = "data/notifications_temp.txt";

    ofstream file(tempFile);

    if (!file.is_open()) {
        cout << "Error creating temporary file!\n";
        return false;
    }

    for (const auto& fields : records) {
        if (fields.size() != 7) {
            continue;
        }

        for (size_t i = 0; i < fields.size(); i++) {
            if (i > 0) {
                file << "|";
            }

            file << fields[i];
        }

        file << "\n";
    }

    file.close();

    if (!file) {
        remove(tempFile.c_str());
        cout << "Error writing temporary file!\n";
        return false;
    }

    if (rename(tempFile.c_str(), FILE_PATH.c_str()) != 0) {
        remove(tempFile.c_str());
        cout << "Error replacing notification file!\n";
        return false;
    }

    return true;
}

}  // namespace

// 1. Add New Notification
void NotificationManager::addNewNotification() const {
    cout << "\n--- Add New Notification ---\n";

    string memberID = readText("Enter Member ID: ");
    string title = readText("Enter Notification Title: ");
    string message = readText("Enter Notification Message: ");
    string date = readText("Enter Date (DD-MM-YYYY): ");
    string type = readText("Enter Notification Type: ");

    if (memberID.empty() || title.empty() || message.empty() || date.empty() || type.empty()) {
        cout << "All fields are required!\n";
        return;
    }

    saveNotification(memberID, title, message, date, type);
}

// 2. View All Notifications
void NotificationManager::viewAllNotifications() const {
    cout << "\n--- All Notifications ---\n";

    ifstream file(FILE_PATH);

    if (!file.is_open()) {
        cout << "No notification file found!\n";
        return;
    }

    string line;
    int count = 0;

    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        vector<string> fields = splitRecord(line);

        printNotification(fields);
        count++;
    }

    cout << "\nTotal Notifications: " << count << "\n";
}

// 3. Search Notification by ID
void NotificationManager::searchNotificationByID() const {
    cout << "\n--- Search Notification by ID ---\n";

    string id = readText("Enter Notification ID: ");

    ifstream file(FILE_PATH);
    string line;
    bool found = false;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (fields.size() == 7 && fields[0] == id) {
            printNotification(fields);
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Notification not found!\n";
    }
}

// 4. Search Notification by Member ID
void NotificationManager::searchNotificationByMemberID() const {
    cout << "\n--- Search by Member ID ---\n";

    string memberID = readText("Enter Member ID: ");

    ifstream file(FILE_PATH);
    string line;
    int count = 0;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (fields.size() == 7 && fields[1] == memberID) {
            printNotification(fields);
            count++;
        }
    }

    if (count == 0) {
        cout << "No notifications found for this member!\n";
    }
}

// 5. Membership Expiry Notification
void NotificationManager::sendMembershipExpiryNotification() const {
    createReminder("Membership Expiry");
}

// 6. Payment Due Notification
void NotificationManager::sendPaymentDueNotification() const {
    createReminder("Payment Due");
}

// 7. Attendance Reminder
void NotificationManager::sendAttendanceReminder() const {
    createReminder("Attendance");
}

// 8. Workout Reminder
void NotificationManager::sendWorkoutReminder() const {
    createReminder("Workout");
}

// 9. Diet Plan Reminder
void NotificationManager::sendDietPlanReminder() const {
    createReminder("Diet Plan");
}

// 10. Update Notification Status
void NotificationManager::updateNotificationStatus() const {
    cout << "\n--- Update Notification Status ---\n";

    string id = readText("Enter Notification ID: ");

    ifstream file(FILE_PATH);

    if (!file.is_open()) {
        cout << "Notification file not found!\n";
        return;
    }

    vector<vector<string>> records;
    string line;
    bool found = false;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (fields.size() == 7 && fields[0] == id) {
            found = true;

            cout << "\nCurrent Status: " << fields[6] << "\n";
            cout << "1. Pending\n";
            cout << "2. Sent\n";
            cout << "3. Read\n";

            string choice = readText("Select New Status: ");

            if (choice == "1") {
                fields[6] = "Pending";
            } else if (choice == "2") {
                fields[6] = "Sent";
            } else if (choice == "3") {
                fields[6] = "Read";
            } else {
                cout << "Invalid status choice!\n";
                return;
            }
        }

        if (fields.size() == 7) {
            records.push_back(fields);
        }
    }

    file.close();

    if (!found) {
        cout << "Notification not found!\n";
        return;
    }

    if (replaceNotificationFile(records)) {
        cout << "Notification status updated successfully!\n";
    }
}

// 11. Delete Notification
void NotificationManager::deleteNotification() const {
    cout << "\n--- Delete Notification ---\n";

    string id = readText("Enter Notification ID: ");

    ifstream file(FILE_PATH);

    if (!file.is_open()) {
        cout << "Notification file not found!\n";
        return;
    }

    vector<vector<string>> records;
    string line;
    bool found = false;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (fields.size() == 7 && fields[0] == id) {
            found = true;
            continue;
        }

        if (fields.size() == 7) {
            records.push_back(fields);
        }
    }

    file.close();

    if (!found) {
        cout << "Notification not found!\n";
        return;
    }

    string confirm = readText("Are you sure? (y/n): ");

    if (confirm != "y" && confirm != "Y") {
        cout << "Delete cancelled.\n";
        return;
    }

    if (replaceNotificationFile(records)) {
        cout << "Notification deleted successfully!\n";
    }
}

// 12. View Notification Summary
void NotificationManager::viewNotificationSummary() const {
    cout << "\n--- Notification Summary ---\n";

    ifstream file(FILE_PATH);

    if (!file.is_open()) {
        cout << "No notification records found!\n";
        return;
    }

    int total = 0;
    int pending = 0;
    int sent = 0;
    int read = 0;

    string line;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (fields.size() != 7) {
            continue;
        }

        total++;

        if (fields[6] == "Pending") {
            pending++;
        } else if (fields[6] == "Sent") {
            sent++;
        } else if (fields[6] == "Read") {
            read++;
        }
    }

    cout << "\nTotal Notifications : " << total;
    cout << "\nPending             : " << pending;
    cout << "\nSent                : " << sent;
    cout << "\nRead                : " << read;
    cout << "\n========================================\n";
}