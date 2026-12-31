
#include "TrainerManager.h"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <vector>

#include "FileManager.h"
#include "IDGenerator.h"
#include "Trainer.h"
#include "Validator.h"

using namespace std;

namespace {

string readTrainerText(const string& prompt) {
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

int readTrainerInt(const string& prompt, int minimum, int maximum) {
    int value;

    while (true) {
        cout << prompt;

        if (cin >> value && value >= minimum && value <= maximum) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid number. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readSalary() {
    double value;

    while (true) {
        cout << "Monthly salary: ";

        if (cin >> value && Validator::isValidPositiveNumber(value)) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Enter a positive salary.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

vector<string> splitTrainer(const string& line) {
    vector<string> parts;
    string part;
    istringstream stream(line);

    while (getline(stream, part, '|')) {
        parts.push_back(part);
    }

    return parts;
}

}  // namespace

// Add Trainer
void TrainerManager::addTrainer() {
    cout << "\n--- Add New Trainer ---\n";

    string name;

    while (true) {
        name = readTrainerText("Name: ");

        if (Validator::isValidName(name)) {
            break;
        }

        cout << "Invalid name.\n";
    }

    int age = readTrainerInt("Age (18-100): ", 18, 100);
    string gender = readTrainerText("Gender: ");

    string phone;

    while (true) {
        phone = readTrainerText("Phone (11 digits, e.g. 01XXXXXXXXX): ");

        if (Validator::isValidPhone(phone)) {
            break;
        }

        cout << "Invalid phone number format.\n";
    }

    string email;

    while (true) {
        email = readTrainerText("Email: ");

        if (Validator::isValidEmail(email)) {
            break;
        }

        cout << "Invalid email format.\n";
    }

    string specialization = readTrainerText("Specialization: ");
    int experience = readTrainerInt("Experience (years): ", 0, 60);
    double salary = readSalary();

    string id = IDGenerator::generateID("T");

    if (id.empty()) {
        cout << "Could not generate ID. Check data folder permissions.\n";
        return;
    }

    Trainer trainer(id, name, age, gender, phone, email, specialization, experience, salary);

    if (FileManager::appendRecord("data/trainers.txt", trainer.toFileString())) {
        cout << "\nTrainer saved successfully. Generated ID: " << id << '\n';
    } else {
        cout << "Error: Could not save trainer. Check that the data folder exists.\n";
    }
}

// View All Trainers
void TrainerManager::viewTrainers() const {
    cout << "\n--- All Trainers ---\n";

    const auto records = FileManager::readRecords("data/trainers.txt");

    if (records.empty()) {
        cout << "No trainer records found.\n";
        return;
    }

    for (const auto& record : records) {
        const auto p = splitTrainer(record);

        if (p.size() != 9) {
            cout << "Skipping invalid record: " << record << '\n';
            continue;
        }

        cout << "\nTrainer ID    : " << p[0] << "\nName          : " << p[1]
             << "\nAge           : " << p[2] << "\nGender        : " << p[3]
             << "\nPhone         : " << p[4] << "\nEmail         : " << p[5]
             << "\nSpecialization: " << p[6] << "\nExperience    : " << p[7] << " years"
             << "\nSalary        : " << p[8] << "\n";
    }
}

// Search Trainer
void TrainerManager::searchTrainer() const {
    cout << "\n--- Search Trainer ---\n";

    string searchID;

    cout << "Enter Trainer ID: ";
    getline(cin, searchID);

    const auto records = FileManager::readRecords("data/trainers.txt");

    bool found = false;

    for (const auto& record : records) {
        const auto p = splitTrainer(record);

        if (p.size() != 9) {
            continue;
        }

        if (p[0] == searchID) {
            cout << "\nTrainer Found!\n";
            cout << "\nTrainer ID    : " << p[0] << "\nName          : " << p[1]
                 << "\nAge           : " << p[2] << "\nGender        : " << p[3]
                 << "\nPhone         : " << p[4] << "\nEmail         : " << p[5]
                 << "\nSpecialization: " << p[6] << "\nExperience    : " << p[7] << " years"
                 << "\nSalary        : " << p[8] << '\n';

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nTrainer not found!\n";
    }
}

// Delete Trainer
void TrainerManager::deleteTrainer() {
    cout << "\n--- Delete Trainer ---\n";

    string deleteID;

    cout << "Enter Trainer ID to delete: ";
    getline(cin, deleteID);

    const auto records = FileManager::readRecords("data/trainers.txt");

    vector<string> updatedRecords;
    bool found = false;
    string deletedRecord;

    for (const auto& record : records) {
        const auto p = splitTrainer(record);

        if (p.size() == 9 && p[0] == deleteID) {
            found = true;
            deletedRecord = record;
        } else {
            updatedRecords.push_back(record);
        }
    }

    if (!found) {
        cout << "\nTrainer not found!\n";
        return;
    }

    cout << "\nAre you sure you want to delete this trainer? (y/n): ";

    char confirm;
    cin >> confirm;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (confirm != 'y' && confirm != 'Y') {
        cout << "Deletion cancelled.\n";
        return;
    }

    const string originalFile = "data/trainers.txt";
    const string tempFile = "data/trainers_temp.txt";
    const string backupFile = "data/trainers_backup.txt";
    const string archiveFile = "data/deleted_trainers.txt";

    // Create temporary file, including when no records remain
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

    if (rename(originalFile.c_str(), backupFile.c_str()) != 0) {
        remove(tempFile.c_str());
        cout << "Error creating backup file. Original data preserved.\n";
        return;
    }

    // Replace original file
    if (rename(tempFile.c_str(), originalFile.c_str()) == 0) {
        // Save deleted trainer in archive
        if (FileManager::appendRecord(archiveFile, deletedRecord)) {
            remove(backupFile.c_str());

            cout << "\nTrainer deleted successfully!\n";
            cout << "Deleted trainer saved in archive successfully.\n";
        } else {
            // Restore original data if archive saving fails
            remove(originalFile.c_str());

            if (rename(backupFile.c_str(), originalFile.c_str()) == 0) {
                cout << "Archive saving failed. Original trainer data restored.\n";
            } else {
                cout << "CRITICAL ERROR: Original data is in trainers_backup.txt.\n";
            }
        }

    } else {
        if (rename(backupFile.c_str(), originalFile.c_str()) == 0) {
            cout << "Error replacing file. Original data restored.\n";
        } else {
            cout << "CRITICAL ERROR: Original data is in trainers_backup.txt.\n";
        }

        remove(tempFile.c_str());
    }
}

// View Deleted Trainers
void TrainerManager::viewDeletedTrainers() const {
    cout << "\n========== DELETED TRAINERS ==========\n";

    const auto records = FileManager::readRecords("data/deleted_trainers.txt");

    if (records.empty()) {
        cout << "\nNo deleted trainers found.\n";
        return;
    }

    int count = 0;

    for (const auto& record : records) {
        const auto p = splitTrainer(record);

        if (p.size() != 9) {
            continue;
        }

        cout << "\n-----------------------------------\n";
        cout << "Trainer ID    : " << p[0] << '\n';
        cout << "Name          : " << p[1] << '\n';
        cout << "Age           : " << p[2] << '\n';
        cout << "Gender        : " << p[3] << '\n';
        cout << "Phone         : " << p[4] << '\n';
        cout << "Email         : " << p[5] << '\n';
        cout << "Specialization: " << p[6] << '\n';
        cout << "Experience    : " << p[7] << " years\n";
        cout << "Salary        : " << p[8] << '\n';

        count++;
    }

    cout << "\nTotal Deleted Trainers: " << count << '\n';
}

// Update Trainer
void TrainerManager::updateTrainer() {
    cout << "\n--- Update Trainer Information ---\n";

    string updateID;

    cout << "Enter Trainer ID to update: ";
    getline(cin, updateID);

    const string originalFile = "data/trainers.txt";
    const string tempFile = "data/trainers_update_temp.txt";
    const string backupFile = "data/trainers_update_backup.txt";

    const auto records = FileManager::readRecords(originalFile);

    vector<string> updatedRecords;
    bool found = false;

    for (const auto& record : records) {
        vector<string> p = splitTrainer(record);

        if (p.size() != 9) {
            updatedRecords.push_back(record);
            continue;
        }

        if (p[0] != updateID) {
            updatedRecords.push_back(record);
            continue;
        }

        found = true;

        cout << "\nTrainer Found!\n";
        cout << "1. Name          : " << p[1] << '\n';
        cout << "2. Age           : " << p[2] << '\n';
        cout << "3. Gender        : " << p[3] << '\n';
        cout << "4. Phone         : " << p[4] << '\n';
        cout << "5. Email         : " << p[5] << '\n';
        cout << "6. Specialization: " << p[6] << '\n';
        cout << "7. Experience    : " << p[7] << '\n';
        cout << "8. Salary        : " << p[8] << '\n';

        cout << "\nWhich information do you want to update? (1-8): ";

        int choice;

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Update cancelled.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice < 1 || choice > 8) {
            cout << "Invalid choice. Update cancelled.\n";
            return;
        }

        switch (choice) {
            case 1: {
                string name;

                while (true) {
                    name = readTrainerText("Enter new name: ");

                    if (Validator::isValidName(name)) {
                        break;
                    }

                    cout << "Invalid name. Try again.\n";
                }

                p[1] = name;
                break;
            }

            case 2:
                p[2] = to_string(readTrainerInt("Enter new age (18-100): ", 18, 100));
                break;

            case 3:
                p[3] = readTrainerText("Enter new gender: ");
                break;

            case 4: {
                string phone;

                while (true) {
                    phone = readTrainerText("Enter new phone: ");

                    if (Validator::isValidPhone(phone)) {
                        break;
                    }

                    cout << "Invalid phone number format.\n";
                }

                p[4] = phone;
                break;
            }

            case 5: {
                string email;

                while (true) {
                    email = readTrainerText("Enter new email: ");

                    if (Validator::isValidEmail(email)) {
                        break;
                    }

                    cout << "Invalid email format.\n";
                }

                p[5] = email;
                break;
            }

            case 6:
                p[6] = readTrainerText("Enter new specialization: ");
                break;

            case 7:
                p[7] = to_string(readTrainerInt("Enter new experience (0-60): ", 0, 60));
                break;

            case 8: {
                double salary = readSalary();

                ostringstream salaryStream;
                salaryStream << salary;
                p[8] = salaryStream.str();
                break;
            }
        }

        // Rebuild updated trainer record
        string updatedRecord;

        for (size_t i = 0; i < p.size(); i++) {
            if (i > 0) {
                updatedRecord += "|";
            }

            updatedRecord += p[i];
        }

        updatedRecords.push_back(updatedRecord);

        cout << "\nTrainer information updated successfully!\n";
    }

    if (!found) {
        cout << "\nTrainer not found!\n";
        return;
    }

    // Create temporary file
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

    // Create backup of original file
    remove(backupFile.c_str());

    if (rename(originalFile.c_str(), backupFile.c_str()) != 0) {
        remove(tempFile.c_str());
        cout << "Error creating backup file. Original data preserved.\n";
        return;
    }

    // Replace original file with updated file
    if (rename(tempFile.c_str(), originalFile.c_str()) == 0) {
        remove(backupFile.c_str());

        cout << "\nTrainer information saved successfully!\n";
    } else {
        // Restore original file if replacement fails
        if (rename(backupFile.c_str(), originalFile.c_str()) == 0) {
            cout << "Error replacing file. Original data restored.\n";
        } else {
            cout << "CRITICAL ERROR: Original data is in trainers_update_backup.txt.\n";
        }

        remove(tempFile.c_str());
    }
}