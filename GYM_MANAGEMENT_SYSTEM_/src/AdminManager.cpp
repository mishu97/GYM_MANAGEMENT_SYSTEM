#include "AdminManager.h"

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

namespace {

const string ADMIN_FILE = "data/admins.txt";
const string HISTORY_FILE = "data/admin_login_history.txt";

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string getInput(const string& prompt) {
    string value;

    cout << prompt;
    getline(cin, value);

    return value;
}

vector<Admin> loadAdmins() {
    vector<Admin> admins;
    ifstream file(ADMIN_FILE);

    string line;

    while (getline(file, line)) {
        if (line.empty())
            continue;

        stringstream ss(line);

        string id, name, username, password;
        string email, phone, role, status;

        if (getline(ss, id, '|') && getline(ss, name, '|') && getline(ss, username, '|') &&
            getline(ss, password, '|') && getline(ss, email, '|') && getline(ss, phone, '|') &&
            getline(ss, role, '|') && getline(ss, status)) {
            admins.emplace_back(id, name, username, password, email, phone, role, status);
        }
    }

    return admins;
}

bool saveAdmins(const vector<Admin>& admins) {
    ofstream file(ADMIN_FILE);

    if (!file) {
        cout << "Error opening admin file!\n";
        return false;
    }

    for (const Admin& admin : admins) {
        file << admin.getAdminID() << "|" << admin.getAdminName() << "|" << admin.getUsername()
             << "|" << admin.getPassword() << "|" << admin.getEmail() << "|" << admin.getPhone()
             << "|" << admin.getRole() << "|" << admin.getStatus() << "\n";
    }

    return true;
}

int findAdminByID(const vector<Admin>& admins, const string& id) {
    for (int i = 0; i < static_cast<int>(admins.size()); i++) {
        if (admins[i].getAdminID() == id) {
            return i;
        }
    }

    return -1;
}

int findAdminByUsername(const vector<Admin>& admins, const string& username) {
    for (int i = 0; i < static_cast<int>(admins.size()); i++) {
        if (admins[i].getUsername() == username) {
            return i;
        }
    }

    return -1;
}

string generateAdminID(const vector<Admin>& admins) {
    int highestID = 0;

    for (const Admin& admin : admins) {
        string id = admin.getAdminID();

        if (id.length() > 1 && id[0] == 'A') {
            try {
                int number = stoi(id.substr(1));

                if (number > highestID) {
                    highestID = number;
                }
            } catch (...) {
                // Ignore invalid ID
            }
        }
    }

    stringstream ss;
    ss << "A";

    if (highestID + 1 < 10) {
        ss << "000";
    } else if (highestID + 1 < 100) {
        ss << "00";
    } else if (highestID + 1 < 1000) {
        ss << "0";
    }

    ss << highestID + 1;

    return ss.str();
}

bool validField(const string& value) {
    return !value.empty() && value.find('|') == string::npos;
}

void displayAdmin(const Admin& admin) {
    cout << "\n---------- ADMIN INFORMATION ----------\n";
    cout << "Admin ID : " << admin.getAdminID() << "\n";
    cout << "Name     : " << admin.getAdminName() << "\n";
    cout << "Username : " << admin.getUsername() << "\n";
    cout << "Email    : " << admin.getEmail() << "\n";
    cout << "Phone    : " << admin.getPhone() << "\n";
    cout << "Role     : " << admin.getRole() << "\n";
    cout << "Status   : " << admin.getStatus() << "\n";
    cout << "---------------------------------------\n";
}

void saveLoginHistory(const string& username, const string& status) {
    ofstream file(HISTORY_FILE, ios::app);

    if (file) {
        file << username << "|" << status << "\n";
    }
}

bool hasActiveAdmin(const vector<Admin>& admins) {
    for (const Admin& admin : admins) {
        if (admin.getStatus() == "Active") {
            return true;
        }
    }

    return false;
}

}  // namespace

// 1. Create Admin Account
void AdminManager::createAdminAccount() const {
    vector<Admin> admins = loadAdmins();

    cout << "\n===== CREATE ADMIN ACCOUNT =====\n";

    string name = getInput("Enter Admin Name: ");
    string username = getInput("Enter Username: ");
    string password = getInput("Enter Password: ");
    string email = getInput("Enter Email: ");
    string phone = getInput("Enter Phone: ");
    string role = getInput("Enter Role (Admin/Manager): ");

    if (!validField(name) || !validField(username) || !validField(password) || !validField(email) ||
        !validField(phone) || !validField(role)) {
        cout << "Invalid or empty input!\n";
        return;
    }

    if (findAdminByUsername(admins, username) != -1) {
        cout << "Username already exists!\n";
        return;
    }

    string id = generateAdminID(admins);

    Admin newAdmin(id, name, username, password, email, phone, role, "Active");

    admins.push_back(newAdmin);

    if (saveAdmins(admins)) {
        cout << "\nAdmin account created successfully!\n";
        cout << "Generated Admin ID: " << id << "\n";
    }
}

// 2. Admin Login
bool AdminManager::adminLogin() const {
    vector<Admin> admins = loadAdmins();

    cout << "\n===== ADMIN LOGIN =====\n";

    string username = getInput("Enter Username: ");
    string password = getInput("Enter Password: ");

    int index = findAdminByUsername(admins, username);

    if (index == -1) {
        cout << "Admin account not found!\n";
        saveLoginHistory(username, "Failed");
        return false;
    }

    if (admins[index].getPassword() != password) {
        cout << "Incorrect password!\n";
        saveLoginHistory(username, "Failed");
        return false;
    }

    if (admins[index].getStatus() != "Active") {
        cout << "Your account is inactive!\n";
        saveLoginHistory(username, "Blocked");
        return false;
    }

    cout << "\nLogin successful!\n";
    cout << "Welcome, " << admins[index].getAdminName() << "!\n";

    saveLoginHistory(username, "Success");

    return true;
}

// 3. View Admin Profile
void AdminManager::viewAdminProfile() const {
    vector<Admin> admins = loadAdmins();

    string id = getInput("Enter Admin ID: ");

    int index = findAdminByID(admins, id);

    if (index == -1) {
        cout << "Admin not found!\n";
        return;
    }

    displayAdmin(admins[index]);
}

// 4. Update Admin Profile
void AdminManager::updateAdminProfile() const {
    vector<Admin> admins = loadAdmins();

    string id = getInput("Enter Admin ID: ");

    int index = findAdminByID(admins, id);

    if (index == -1) {
        cout << "Admin not found!\n";
        return;
    }

    cout << "\nEnter new information:\n";

    string name = getInput("New Name: ");
    string email = getInput("New Email: ");
    string phone = getInput("New Phone: ");

    if (!validField(name) || !validField(email) || !validField(phone)) {
        cout << "Invalid input!\n";
        return;
    }

    admins[index].setAdminName(name);
    admins[index].setEmail(email);
    admins[index].setPhone(phone);

    if (saveAdmins(admins)) {
        cout << "Admin profile updated successfully!\n";
    }
}

// 5. Change Password
void AdminManager::changePassword() const {
    vector<Admin> admins = loadAdmins();

    string username = getInput("Enter Username: ");

    int index = findAdminByUsername(admins, username);

    if (index == -1) {
        cout << "Admin not found!\n";
        return;
    }

    string oldPassword = getInput("Enter Current Password: ");

    if (admins[index].getPassword() != oldPassword) {
        cout << "Current password is incorrect!\n";
        return;
    }

    string newPassword = getInput("Enter New Password: ");
    string confirmPassword = getInput("Confirm New Password: ");

    if (!validField(newPassword)) {
        cout << "Invalid password!\n";
        return;
    }

    if (newPassword != confirmPassword) {
        cout << "Password confirmation does not match!\n";
        return;
    }

    admins[index].setPassword(newPassword);

    if (saveAdmins(admins)) {
        cout << "Password changed successfully!\n";
    }
}

// 6. Forgot Password
void AdminManager::forgotPassword() const {
    vector<Admin> admins = loadAdmins();

    string username = getInput("Enter Username: ");
    string email = getInput("Enter Registered Email: ");

    int index = findAdminByUsername(admins, username);

    if (index == -1 || admins[index].getEmail() != email) {
        cout << "Username or email does not match!\n";
        return;
    }

    string newPassword = getInput("Enter New Password: ");

    if (!validField(newPassword)) {
        cout << "Invalid password!\n";
        return;
    }

    admins[index].setPassword(newPassword);

    if (saveAdmins(admins)) {
        cout << "Password reset successfully!\n";
    }
}

// 7. View All Admin Accounts
void AdminManager::viewAllAdminAccounts() const {
    vector<Admin> admins = loadAdmins();

    if (admins.empty()) {
        cout << "No admin accounts found!\n";
        return;
    }

    cout << "\n===== ALL ADMIN ACCOUNTS =====\n";

    for (const Admin& admin : admins) {
        displayAdmin(admin);
    }
}

// 8. Search Admin by ID
void AdminManager::searchAdminByID() const {
    vector<Admin> admins = loadAdmins();

    string id = getInput("Enter Admin ID: ");

    int index = findAdminByID(admins, id);

    if (index == -1) {
        cout << "Admin not found!\n";
        return;
    }

    displayAdmin(admins[index]);
}

// 9. Update Admin Role
void AdminManager::updateAdminRole() const {
    vector<Admin> admins = loadAdmins();

    string id = getInput("Enter Admin ID: ");

    int index = findAdminByID(admins, id);

    if (index == -1) {
        cout << "Admin not found!\n";
        return;
    }

    string role = getInput("Enter New Role: ");

    if (!validField(role)) {
        cout << "Invalid role!\n";
        return;
    }

    admins[index].setRole(role);

    if (saveAdmins(admins)) {
        cout << "Admin role updated successfully!\n";
    }
}

// 10. Activate / Deactivate Admin Account
void AdminManager::updateAdminStatus() const {
    vector<Admin> admins = loadAdmins();

    string id = getInput("Enter Admin ID: ");

    int index = findAdminByID(admins, id);

    if (index == -1) {
        cout << "Admin not found!\n";
        return;
    }

    cout << "1. Activate Account\n";
    cout << "2. Deactivate Account\n";
    cout << "Enter Choice: ";

    int choice;

    if (!(cin >> choice)) {
        clearInput();
        cout << "Invalid input!\n";
        return;
    }

    clearInput();

    if (choice == 1) {
        admins[index].setStatus("Active");
    } else if (choice == 2) {
        if (admins.size() == 1 || (admins[index].getStatus() == "Active" &&
                                   count_if(admins.begin(), admins.end(), [](const Admin& a) {
                                       return a.getStatus() == "Active";
                                   }) <= 1)) {
            cout << "Cannot deactivate the last active admin!\n";
            return;
        }

        admins[index].setStatus("Inactive");
    } else {
        cout << "Invalid choice!\n";
        return;
    }

    if (saveAdmins(admins)) {
        cout << "Admin status updated successfully!\n";
    }
}

// 11. Delete Admin Account
void AdminManager::deleteAdminAccount() const {
    vector<Admin> admins = loadAdmins();

    string id = getInput("Enter Admin ID: ");

    int index = findAdminByID(admins, id);

    if (index == -1) {
        cout << "Admin not found!\n";
        return;
    }

    if (admins[index].getStatus() == "Active") {
        int activeCount = 0;

        for (const Admin& admin : admins) {
            if (admin.getStatus() == "Active") {
                activeCount++;
            }
        }

        if (activeCount <= 1) {
            cout << "Cannot delete the last active admin!\n";
            return;
        }
    }

    cout << "Are you sure you want to delete this account? (Y/N): ";

    char confirm;
    cin >> confirm;
    clearInput();

    if (confirm != 'Y' && confirm != 'y') {
        cout << "Deletion cancelled.\n";
        return;
    }

    admins.erase(admins.begin() + index);

    if (saveAdmins(admins)) {
        cout << "Admin account deleted successfully!\n";
    }
}

// 12. View Admin Login History
void AdminManager::viewAdminLoginHistory() const {
    ifstream file(HISTORY_FILE);

    if (!file) {
        cout << "No login history found!\n";
        return;
    }

    cout << "\n===== ADMIN LOGIN HISTORY =====\n";

    string line;
    bool found = false;

    while (getline(file, line)) {
        if (line.empty())
            continue;

        string username, status;

        stringstream ss(line);

        if (getline(ss, username, '|') && getline(ss, status)) {
            cout << "Username: " << username << " | Status: " << status << "\n";

            found = true;
        }
    }

    if (!found) {
        cout << "No login history available!\n";
    }
}

// 13. Admin Logout
void AdminManager::adminLogout() const {
    cout << "\nAdmin logged out successfully!\n";
}