
#include "MemberManager.h"

#include <cstdio>   // For remove() and rename()
#include <fstream>  // For file operations
#include <iostream>
#include <limits>
#include <sstream>
#include <vector>

#include "FileManager.h"
#include "IDGenerator.h"
#include "Member.h"
#include "Validator.h"

using namespace std;

namespace {

string readText(const string& prompt) {
    string value;

    while (true) {
        cout << prompt;
        getline(cin, value);

        if (value.empty() || Validator::containsDelimiter(value)) {
            cout << "Input cannot be empty or contain the | character. Try again.\n";
        } else {
            return value;
        }
    }
}

int readAge() {
    int age;

    while (true) {
        cout << "Age (16-100): ";

        if (cin >> age && Validator::isValidAge(age)) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return age;
        }

        cout << "Invalid age. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

vector<string> split(const string& line) {
    vector<string> parts;
    string part;

    istringstream stream(line);

    while (getline(stream, part, '|')) {
        parts.push_back(part);
    }

    return parts;
}

}  // namespace

// ================= ADD MEMBER =================

void MemberManager::addMember() {
    cout << "\n--- Add New Member ---\n";

    string name;

    while (true) {
        name = readText("Name: ");

        if (Validator::isValidName(name))
            break;

        cout << "Name may contain letters, spaces, dot or hyphen only.\n";
    }

    int age = readAge();
    string gender = readText("Gender: ");

    string phone;

    while (true) {
        phone = readText("Phone (11 digits, e.g. 01XXXXXXXXX): ");

        if (Validator::isValidPhone(phone))
            break;

        cout << "Invalid phone number format.\n";
    }

    string email;

    while (true) {
        email = readText("Email: ");

        if (Validator::isValidEmail(email))
            break;

        cout << "Invalid email format.\n";
    }

    string address = readText("Address: ");
    string joiningDate = readText("Joining date (DD-MM-YYYY): ");

    string id = IDGenerator::generateID("M");

    if (id.empty()) {
        cout << "Could not generate ID. Check data folder permissions.\n";
        return;
    }

    Member member(id, name, age, gender, phone, email, address, joiningDate);

    if (FileManager::appendRecord("data/members.txt", member.toFileString())) {
        cout << "\nMember saved successfully. Generated ID: " << id << '\n';
    } else {
        cout << "Error: Could not save member. Check that the data folder exists.\n";
    }
}

// ================= VIEW MEMBERS =================

void MemberManager::viewMembers() const {
    cout << "\n--- All Members ---\n";

    const auto records = FileManager::readRecords("data/members.txt");

    if (records.empty()) {
        cout << "No member records found.\n";
        return;
    }

    for (const auto& record : records) {
        const auto p = split(record);

        if (p.size() != 8) {
            cout << "Skipping invalid record: " << record << '\n';
            continue;
        }

        cout << "\nMember ID   : " << p[0] << "\nName        : " << p[1]
             << "\nAge         : " << p[2] << "\nGender      : " << p[3]
             << "\nPhone       : " << p[4] << "\nEmail       : " << p[5]
             << "\nAddress     : " << p[6] << "\nJoining Date: " << p[7] << "\n";
    }
}

// ================= SEARCH MEMBER =================

void MemberManager::searchMember() const {
    cout << "\n--- Search Member ---\n";

    string searchID;

    cout << "Enter Member ID: ";
    getline(cin, searchID);

    const auto records = FileManager::readRecords("data/members.txt");

    bool found = false;

    for (const auto& record : records) {
        const auto p = split(record);

        if (p.size() != 8)
            continue;

        if (p[0] == searchID) {
            cout << "\nMember Found!\n";
            cout << "-------------------------\n";
            cout << "Member ID   : " << p[0] << '\n';
            cout << "Name        : " << p[1] << '\n';
            cout << "Age         : " << p[2] << '\n';
            cout << "Gender      : " << p[3] << '\n';
            cout << "Phone       : " << p[4] << '\n';
            cout << "Email       : " << p[5] << '\n';
            cout << "Address     : " << p[6] << '\n';
            cout << "Joining Date: " << p[7] << '\n';
            cout << "-------------------------\n";

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nMember not found!\n";
    }
}

// ================= DELETE MEMBER =================

void MemberManager::deleteMember() {
    cout << "\n--- Delete Member ---\n";

    string deleteID;

    cout << "Enter Member ID to delete: ";
    getline(cin, deleteID);

    const auto records = FileManager::readRecords("data/members.txt");

    vector<string> updatedRecords;
    bool found = false;
    string deletedRecord;  // Create a vector to hold the updated records after deletion

    for (const auto& record : records) {
        const auto p = split(record);
        if (p.size() == 8 && p[0] == deleteID) {
            found = true;
            deletedRecord = record;
        } else {
            updatedRecords.push_back(record);
        }
    }

    if (!found) {
        cout << "\nMember not found!\n";
        return;
    }

    cout << "\nAre you sure you want to delete this member? (y/n): ";

    char confirm;
    cin >> confirm;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (confirm != 'y' && confirm != 'Y') {
        cout << "Deletion cancelled.\n";
        return;
    }

    const string originalFile = "data/members.txt";
    const string tempFile = "data/members_temp.txt";
    const string backupFile = "data/members_backup.txt";

    // Create a fresh temporary file
    remove(tempFile.c_str());

    ofstream out(tempFile, ios::out | ios::trunc);

    if (!out) {
        cout << "Error creating temporary file. Original data preserved.\n";
        return;
    }

    for (const auto& record : updatedRecords) {
        out << record << '\n';
    }

    out.close();

    if (!out) {
        remove(tempFile.c_str());
        cout << "Error writing temporary file. Original data preserved.\n";
        return;
    }

    // Move original file to backup
    remove(backupFile.c_str());

    if (std::rename(originalFile.c_str(), backupFile.c_str()) != 0) {
        remove(tempFile.c_str());
        cout << "Error creating backup file. Original data preserved.\n";
        return;
    }

    // Replace original file with updated temporary file

    if (std::rename(tempFile.c_str(), originalFile.c_str()) == 0) {
        // Save deleted member into archive
        if (FileManager::appendRecord("data/deleted_members.txt", deletedRecord)) {
            remove(backupFile.c_str());
            cout << "\nMember deleted successfully!\n";
            cout << "Deleted member saved in archive successfully!\n";
        } else {
            // Restore original member file if archive saving fails
            remove(originalFile.c_str());

            if (std::rename(backupFile.c_str(), originalFile.c_str()) == 0) {
                cout << "Archive saving failed. Original member data restored.\n";
            } else {
                cout << "CRITICAL ERROR: Original data is in members_backup.txt.\n";
            }
        }

    }

    else {
        // Restore original file if replacement fails
        if (std::rename(backupFile.c_str(), originalFile.c_str()) == 0) {
            cout << "Error replacing file. Original data restored.\n";
        } else {
            cout << "CRITICAL ERROR: Original data is in members_backup.txt. Do not delete that "
                    "file.\n";
        }

        remove(tempFile.c_str());
    }
}

void MemberManager::viewDeletedMembers() const {
    cout << "\n========== DELETED MEMBERS ==========\n";

    const auto records = FileManager::readRecords("data/deleted_members.txt");

    if (records.empty()) {
        cout << "\nNo deleted members found.\n";
        return;
    }

    int count = 0;

    for (const auto& record : records) {
        const auto p = split(record);

        if (p.size() != 8) {
            continue;
        }

        cout << "\n-----------------------------------\n";
        cout << "Member ID : " << p[0] << '\n';
        cout << "Name      : " << p[1] << '\n';
        cout << "Age       : " << p[2] << '\n';
        cout << "Gender    : " << p[3] << '\n';
        cout << "Phone     : " << p[4] << '\n';
        cout << "Email     : " << p[5] << '\n';
        cout << "Address   : " << p[6] << '\n';
        cout << "Join Date : " << p[7] << '\n';

        count++;
    }

    cout << "\nTotal Deleted Members: " << count << '\n';
}

// ================= UPDATE MEMBER =================

void MemberManager::updateMember() {
    cout << "\n========== UPDATE MEMBER ==========\n";

    string updateID;

    cout << "Enter Member ID to update: ";
    getline(cin, updateID);

    const auto records = FileManager::readRecords("data/members.txt");

    vector<string> updatedRecords;
    bool found = false;

    for (const auto& record : records) {
        vector<string> p = split(record);

        if (p.size() != 8) {
            updatedRecords.push_back(record);
            continue;
        }

        if (p[0] == updateID) {
            found = true;

            cout << "\nMember Found!\n";
            cout << "1. Name         : " << p[1] << '\n';
            cout << "2. Age          : " << p[2] << '\n';
            cout << "3. Gender       : " << p[3] << '\n';
            cout << "4. Phone        : " << p[4] << '\n';
            cout << "5. Email        : " << p[5] << '\n';
            cout << "6. Address      : " << p[6] << '\n';
            cout << "7. Joining Date : " << p[7] << '\n';

            cout << "\nSelect information to update (0 to cancel): ";

            int choice;

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid choice.\n";
                return;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
                case 1: {
                    string name;

                    while (true) {
                        name = readText("Enter new name: ");

                        if (Validator::isValidName(name))
                            break;

                        cout << "Invalid name. Try again.\n";
                    }

                    p[1] = name;
                    break;
                }

                case 2:
                    p[2] = to_string(readAge());
                    break;

                case 3:
                    p[3] = readText("Enter new gender: ");
                    break;

                case 4: {
                    string phone;

                    while (true) {
                        phone = readText("Enter new phone: ");

                        if (Validator::isValidPhone(phone))
                            break;

                        cout << "Invalid phone number. Try again.\n";
                    }

                    p[4] = phone;
                    break;
                }

                case 5: {
                    string email;

                    while (true) {
                        email = readText("Enter new email: ");

                        if (Validator::isValidEmail(email))
                            break;

                        cout << "Invalid email. Try again.\n";
                    }

                    p[5] = email;
                    break;
                }

                case 6:
                    p[6] = readText("Enter new address: ");
                    break;

                case 7:
                    p[7] = readText("Enter new joining date: ");
                    break;

                case 0:
                    cout << "Update cancelled.\n";
                    return;

                default:
                    cout << "Invalid choice.\n";
                    return;
            }

            // Rebuild updated member record
            string newRecord;

            for (size_t i = 0; i < p.size(); i++) {
                if (i > 0)
                    newRecord += "|";
                newRecord += p[i];
            }

            updatedRecords.push_back(newRecord);

        } else {
            updatedRecords.push_back(record);
        }
    }

    if (!found) {
        cout << "\nMember not found!\n";
        return;
    }

    // Save updated records to temporary file
    const string originalFile = "data/members.txt";
    const string tempFile = "data/members_update_temp.txt";
    const string backupFile = "data/members_update_backup.txt";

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
        cout << "Error writing updated data.\n";
        return;
    }

    // Backup original file
    remove(backupFile.c_str());

    if (rename(originalFile.c_str(), backupFile.c_str()) != 0) {
        remove(tempFile.c_str());
        cout << "Could not create backup. Original data preserved.\n";
        return;
    }

    // Replace original file
    if (rename(tempFile.c_str(), originalFile.c_str()) == 0) {
        remove(backupFile.c_str());
        cout << "\nMember information updated successfully!\n";
    } else {
        if (rename(backupFile.c_str(), originalFile.c_str()) == 0) {
            cout << "Update failed. Original data restored.\n";
        } else {
            cout << "CRITICAL ERROR: Check members_update_backup.txt.\n";
        }

        remove(tempFile.c_str());
    }
}
