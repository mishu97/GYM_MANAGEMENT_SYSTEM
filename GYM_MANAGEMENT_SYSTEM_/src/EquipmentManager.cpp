#include "EquipmentManager.h"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "Equipment.h"
#include "IDGenerator.h"

using namespace std;

namespace {

const string EQUIPMENT_FILE = "data/equipment.txt";
const string MAINTENANCE_FILE = "data/equipment_maintenance.txt";
const string PURCHASE_FILE = "data/equipment_purchase.txt";
const string USAGE_FILE = "data/equipment_usage.txt";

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

// Read non-negative integer
int readNonNegativeInt(const string& prompt) {
    int value;

    while (true) {
        cout << prompt;

        if (cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Please enter zero or a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Read non-negative price
double readPrice(const string& prompt) {
    double value;

    while (true) {
        cout << prompt;

        if (cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid price. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Check equipment ID
bool equipmentExists(const string& id) {
    ifstream file(EQUIPMENT_FILE);
    string line;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (!fields.empty() && fields[0] == id) {
            return true;
        }
    }

    return false;
}

// Find equipment
bool findEquipment(const string& id, Equipment& equipment) {
    ifstream file(EQUIPMENT_FILE);
    string line;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (fields.size() == 8 && fields[0] == id) {
            equipment = Equipment(fields[0], fields[1], fields[2], stoi(fields[3]), stod(fields[4]),
                                  fields[5], fields[6], fields[7]);

            return true;
        }
    }

    return false;
}

// Display equipment
void displayEquipment(const Equipment& e) {
    cout << "\nEquipment ID   : " << e.getEquipmentID()
         << "\nEquipment Name : " << e.getEquipmentName()
         << "\nCategory       : " << e.getCategory() << "\nQuantity       : " << e.getQuantity()
         << "\nPurchase Price : " << fixed << setprecision(2) << e.getPurchasePrice()
         << "\nPurchase Date  : " << e.getPurchaseDate()
         << "\nCondition      : " << e.getCondition() << "\nStatus         : " << e.getStatus()
         << "\n";
}

// Read all equipment records
vector<Equipment> readAllEquipment() {
    vector<Equipment> equipmentList;

    ifstream file(EQUIPMENT_FILE);
    string line;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        if (fields.size() == 8) {
            try {
                equipmentList.emplace_back(fields[0], fields[1], fields[2], stoi(fields[3]),
                                           stod(fields[4]), fields[5], fields[6], fields[7]);
            } catch (...) {
                // Skip invalid records
            }
        }
    }

    return equipmentList;
}

// Save all equipment records
bool saveAllEquipment(const vector<Equipment>& list) {
    const string tempFile = EQUIPMENT_FILE + ".tmp";
    const string backupFile = EQUIPMENT_FILE + ".bak";

    {
        ofstream file(tempFile);

        if (!file) {
            return false;
        }

        for (const auto& equipment : list) {
            file << equipment.toFileString() << '\n';
        }

        if (!file) {
            file.close();
            remove(tempFile.c_str());
            return false;
        }
    }

    ifstream check(EQUIPMENT_FILE);
    bool originalExists = check.good();
    check.close();

    if (originalExists) {
        remove(backupFile.c_str());

        if (rename(EQUIPMENT_FILE.c_str(), backupFile.c_str()) != 0) {
            remove(tempFile.c_str());
            return false;
        }
    }

    if (rename(tempFile.c_str(), EQUIPMENT_FILE.c_str()) != 0) {
        if (originalExists) {
            rename(backupFile.c_str(), EQUIPMENT_FILE.c_str());
        }

        remove(tempFile.c_str());
        return false;
    }

    if (originalExists) {
        remove(backupFile.c_str());
    }

    return true;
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

// Check valid condition
bool validCondition(const string& condition) {
    return condition == "Good" || condition == "Fair" || condition == "Poor" ||
           condition == "Damaged";
}

// Check valid status
bool validStatus(const string& status) {
    return status == "Active" || status == "Inactive" || status == "Under Maintenance";
}

}  // namespace
// 1. Add New Equipment
void EquipmentManager::addNewEquipment() {
    cout << "\n========== ADD NEW EQUIPMENT ==========\n";

    string name = readText("Enter Equipment Name: ");
    string category = readText("Enter Category: ");
    int quantity = readPositiveInt("Enter Quantity: ");
    double price = readPrice("Enter Purchase Price: ");
    string date = readDate("Enter Purchase Date (YYYY-MM-DD): ");

    string condition;

    do {
        condition = readText("Enter Condition (Good/Fair/Poor/Damaged): ");

        if (!validCondition(condition)) {
            cout << "Invalid condition.\n";
        }
    } while (!validCondition(condition));

    string status = "Active";

    string id = IDGenerator::generateID("EQ");

    Equipment equipment(id, name, category, quantity, price, date, condition, status);

    ofstream file(EQUIPMENT_FILE, ios::app);

    if (!file) {
        cout << "Unable to open equipment file.\n";
        return;
    }

    file << equipment.toFileString() << '\n';

    if (!file) {
        cout << "Error saving equipment.\n";
        return;
    }

    cout << "\nEquipment added successfully!\n";
    cout << "Generated Equipment ID: " << id << '\n';
}

// 2. View All Equipment
void EquipmentManager::viewAllEquipment() const {
    cout << "\n========== ALL EQUIPMENT ==========\n";

    vector<Equipment> list = readAllEquipment();

    if (list.empty()) {
        cout << "No equipment found.\n";
        return;
    }

    for (const auto& equipment : list) {
        displayEquipment(equipment);
        cout << "----------------------------------\n";
    }
}

// 3. Search Equipment by ID
void EquipmentManager::searchEquipmentByID() const {
    cout << "\n========== SEARCH EQUIPMENT ==========\n";

    string id = readText("Enter Equipment ID: ");

    Equipment equipment;

    if (findEquipment(id, equipment)) {
        displayEquipment(equipment);
    } else {
        cout << "Equipment not found.\n";
    }
}

// 4. Update Equipment
void EquipmentManager::updateEquipment() {
    cout << "\n========== UPDATE EQUIPMENT ==========\n";

    string id = readText("Enter Equipment ID: ");

    vector<Equipment> list = readAllEquipment();
    bool found = false;

    for (auto& equipment : list) {
        if (equipment.getEquipmentID() == id) {
            found = true;

            displayEquipment(equipment);

            cout << "\nEnter New Information:\n";

            equipment.setEquipmentName(readText("Enter Equipment Name: "));

            equipment.setCategory(readText("Enter Category: "));

            equipment.setQuantity(readNonNegativeInt("Enter Quantity: "));

            equipment.setPurchasePrice(readPrice("Enter Purchase Price: "));

            equipment.setPurchaseDate(readDate("Enter Purchase Date (YYYY-MM-DD): "));

            string condition;

            do {
                condition = readText("Enter Condition (Good/Fair/Poor/Damaged): ");

                if (!validCondition(condition)) {
                    cout << "Invalid condition.\n";
                }
            } while (!validCondition(condition));

            equipment.setCondition(condition);

            break;
        }
    }

    if (!found) {
        cout << "Equipment not found.\n";
        return;
    }

    if (saveAllEquipment(list)) {
        cout << "Equipment updated successfully.\n";
    } else {
        cout << "Error updating equipment.\n";
    }
}

// 5. Delete Equipment
void EquipmentManager::deleteEquipment() {
    cout << "\n========== DELETE EQUIPMENT ==========\n";

    string id = readText("Enter Equipment ID: ");

    vector<Equipment> list = readAllEquipment();

    bool found = false;

    for (const auto& equipment : list) {
        if (equipment.getEquipmentID() == id) {
            found = true;
            displayEquipment(equipment);
            break;
        }
    }

    if (!found) {
        cout << "Equipment not found.\n";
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

    vector<Equipment> updatedList;

    for (const auto& equipment : list) {
        if (equipment.getEquipmentID() != id) {
            updatedList.push_back(equipment);
        }
    }

    if (saveAllEquipment(updatedList)) {
        cout << "Equipment deleted successfully.\n";
    } else {
        cout << "Error deleting equipment.\n";
    }
}

// 6. Track Equipment Quantity
void EquipmentManager::trackEquipmentQuantity() const {
    cout << "\n========== EQUIPMENT QUANTITY ==========\n";

    vector<Equipment> list = readAllEquipment();

    if (list.empty()) {
        cout << "No equipment found.\n";
        return;
    }

    cout << left << setw(15) << "Equipment ID" << setw(25) << "Equipment Name" << setw(15)
         << "Quantity" << '\n';

    cout << string(55, '-') << '\n';

    for (const auto& equipment : list) {
        cout << left << setw(15) << equipment.getEquipmentID() << setw(25)
             << equipment.getEquipmentName() << setw(15) << equipment.getQuantity() << '\n';
    }
}

// 7. Add Maintenance Record
void EquipmentManager::addMaintenanceRecord() {
    cout << "\n========== ADD MAINTENANCE RECORD ==========\n";

    string id = readText("Enter Equipment ID: ");

    Equipment equipment;

    if (!findEquipment(id, equipment)) {
        cout << "Equipment not found.\n";
        return;
    }

    string date = readDate("Enter Maintenance Date (YYYY-MM-DD): ");
    string description = readText("Enter Maintenance Description: ");
    double cost = readPrice("Enter Maintenance Cost: ");

    ofstream file(MAINTENANCE_FILE, ios::app);

    if (!file) {
        cout << "Unable to open maintenance file.\n";
        return;
    }

    file << id << '|' << date << '|' << description << '|' << fixed << setprecision(2) << cost
         << '\n';

    if (!file) {
        cout << "Error saving maintenance record.\n";
        return;
    }

    cout << "Maintenance record added successfully.\n";
}
// 8. View Equipment Condition Status
void EquipmentManager::viewEquipmentConditionStatus() const {
    cout << "\n========== EQUIPMENT CONDITION STATUS ==========\n";

    vector<Equipment> list = readAllEquipment();

    if (list.empty()) {
        cout << "No equipment found.\n";
        return;
    }

    for (const auto& equipment : list) {
        cout << "\nEquipment ID : " << equipment.getEquipmentID()
             << "\nName         : " << equipment.getEquipmentName()
             << "\nCondition    : " << equipment.getCondition()
             << "\nStatus       : " << equipment.getStatus()
             << "\n-----------------------------------\n";
    }
}

// 9. Low Stock Alert
void EquipmentManager::lowStockAlert() const {
    cout << "\n========== LOW STOCK ALERT ==========\n";

    vector<Equipment> list = readAllEquipment();

    bool found = false;

    for (const auto& equipment : list) {
        if (equipment.getQuantity() <= 5) {
            found = true;

            cout << "\nEquipment ID : " << equipment.getEquipmentID()
                 << "\nName         : " << equipment.getEquipmentName()
                 << "\nQuantity     : " << equipment.getQuantity() << "\n";
        }
    }

    if (!found) {
        cout << "No low stock equipment found.\n";
    }
}

// 10. Equipment Usage Report
void EquipmentManager::equipmentUsageReport() const {
    cout << "\n========== EQUIPMENT USAGE REPORT ==========\n";

    ifstream file(USAGE_FILE);

    if (!file) {
        cout << "No equipment usage records found.\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        // Format: EquipmentID|Date|MemberID|Purpose
        if (fields.size() != 4) {
            continue;
        }

        found = true;

        cout << "\nEquipment ID : " << fields[0] << "\nDate         : " << fields[1]
             << "\nMember ID    : " << fields[2] << "\nPurpose      : " << fields[3]
             << "\n-----------------------------------\n";
    }

    if (!found) {
        cout << "No valid usage records found.\n";
    }
}

// 11. Search Equipment by Name
void EquipmentManager::searchEquipmentByName() const {
    cout << "\n========== SEARCH EQUIPMENT BY NAME ==========\n";

    string name = readText("Enter Equipment Name: ");

    vector<Equipment> list = readAllEquipment();

    bool found = false;

    for (const auto& equipment : list) {
        if (equipment.getEquipmentName().find(name) != string::npos) {
            displayEquipment(equipment);
            found = true;
        }
    }

    if (!found) {
        cout << "Equipment not found.\n";
    }
}

// 12. Add Purchase Record
void EquipmentManager::addPurchaseRecord() {
    cout << "\n========== ADD EQUIPMENT PURCHASE RECORD ==========\n";

    string id = readText("Enter Equipment ID: ");

    Equipment equipment;

    if (!findEquipment(id, equipment)) {
        cout << "Equipment not found.\n";
        return;
    }

    string date = readDate("Enter Purchase Date (YYYY-MM-DD): ");
    int quantity = readPositiveInt("Enter Purchased Quantity: ");
    double price = readPrice("Enter Total Purchase Price: ");

    string supplier = readText("Enter Supplier Name: ");

    ofstream file(PURCHASE_FILE, ios::app);

    if (!file) {
        cout << "Unable to open purchase file.\n";
        return;
    }

    // Format:
    // EquipmentID|Date|Quantity|TotalPrice|Supplier

    file << id << '|' << date << '|' << quantity << '|' << fixed << setprecision(2) << price << '|'
         << supplier << '\n';

    if (!file) {
        cout << "Error saving purchase record.\n";
        return;
    }

    cout << "Purchase record added successfully.\n";
}

// 13. View Maintenance History
void EquipmentManager::viewMaintenanceHistory() const {
    cout << "\n========== EQUIPMENT MAINTENANCE HISTORY ==========\n";

    string id = readText("Enter Equipment ID: ");

    Equipment equipment;

    if (!findEquipment(id, equipment)) {
        cout << "Equipment not found.\n";
        return;
    }

    ifstream file(MAINTENANCE_FILE);

    if (!file) {
        cout << "No maintenance history found.\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(file, line)) {
        vector<string> fields = splitRecord(line);

        // Format: EquipmentID|Date|Description|Cost
        if (fields.size() == 4 && fields[0] == id) {
            found = true;

            cout << "\nMaintenance Date : " << fields[1] << "\nDescription      : " << fields[2]
                 << "\nCost             : " << fields[3]
                 << "\n-----------------------------------\n";
        }
    }

    if (!found) {
        cout << "No maintenance history for this equipment.\n";
    }
}

// 14. Update Equipment Status
void EquipmentManager::updateEquipmentStatus() {
    cout << "\n========== UPDATE EQUIPMENT STATUS ==========\n";

    string id = readText("Enter Equipment ID: ");

    vector<Equipment> list = readAllEquipment();

    bool found = false;

    for (auto& equipment : list) {
        if (equipment.getEquipmentID() == id) {
            found = true;

            displayEquipment(equipment);

            string status;

            do {
                status = readText("Enter New Status (Active/Inactive/Under Maintenance): ");

                if (!validStatus(status)) {
                    cout << "Invalid status. Try again.\n";
                }

            } while (!validStatus(status));

            equipment.setStatus(status);
            break;
        }
    }

    if (!found) {
        cout << "Equipment not found.\n";
        return;
    }

    if (saveAllEquipment(list)) {
        cout << "Equipment status updated successfully.\n";
    } else {
        cout << "Error updating equipment status.\n";
    }
}