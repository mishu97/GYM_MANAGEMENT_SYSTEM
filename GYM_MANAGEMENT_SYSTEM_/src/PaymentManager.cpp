
#include "PaymentManager.h"

#include <cctype>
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
#include "Payment.h"
#include "Validator.h"

using namespace std;

namespace {

const string PAYMENT_FILE = "data/payments.txt";
const string MEMBER_FILE = "data/members.txt";
const string MEMBERSHIP_FILE = "data/member_memberships.txt";
const string PLAN_FILE = "data/membership_plans.txt";

// Split file records
vector<string> splitPaymentRecord(const string& line) {
    vector<string> fields;
    string field;
    stringstream ss(line);

    while (getline(ss, field, '|')) {
        fields.push_back(field);
    }

    return fields;
}

// Check member existence
bool paymentMemberExists(const string& memberID) {
    ifstream file(MEMBER_FILE);

    if (!file.is_open()) {
        return false;
    }

    string line;

    while (getline(file, line)) {
        vector<string> fields = splitPaymentRecord(line);

        if (!fields.empty() && fields[0] == memberID) {
            return true;
        }
    }

    return false;
}

// Read text input
string readPaymentText(const string& prompt) {
    string value;

    while (true) {
        cout << prompt;
        getline(cin >> ws, value);

        if (value.empty()) {
            cout << "Input cannot be empty!\n";
            continue;
        }

        if (value.find('|') != string::npos) {
            cout << "The | character is not allowed!\n";
            continue;
        }

        return value;
    }
}

// Validate date
bool isValidPaymentDate(const string& date) {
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

// Current date
string getPaymentCurrentDate() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    char buffer[11];

    strftime(buffer, sizeof(buffer), "%Y-%m-%d", localTime);

    return string(buffer);
}

// Read payment amount
double readPaymentAmount() {
    double amount;

    while (true) {
        cout << "Enter Payment Amount: ";

        if (cin >> amount && amount > 0 && amount <= 1000000000.0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return amount;
        }

        cout << "Invalid amount! Enter a positive amount.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Find active membership plan price
double getMemberPlanPrice(const string& memberID) {
    ifstream membershipFile(MEMBERSHIP_FILE);

    if (!membershipFile.is_open()) {
        return -1.0;
    }

    string line;
    string planID;

    while (getline(membershipFile, line)) {
        vector<string> fields = splitPaymentRecord(line);

        if (fields.size() == 6 && fields[1] == memberID && fields[5] == "Active") {
            planID = fields[2];
        }
    }

    membershipFile.close();

    if (planID.empty()) {
        return -1.0;
    }

    ifstream planFile(PLAN_FILE);

    if (!planFile.is_open()) {
        return -1.0;
    }

    while (getline(planFile, line)) {
        vector<string> fields = splitPaymentRecord(line);

        if (fields.size() == 5 && fields[0] == planID) {
            try {
                return stod(fields[3]);
            } catch (...) {
                return -1.0;
            }
        }
    }

    return -1.0;
}

// Calculate total payments of a member
double getMemberTotalPayments(const string& memberID) {
    ifstream file(PAYMENT_FILE);

    if (!file.is_open()) {
        return 0.0;
    }

    string line;
    double total = 0.0;

    while (getline(file, line)) {
        vector<string> fields = splitPaymentRecord(line);

        if (fields.size() == 6 && fields[1] == memberID) {
            try {
                total += stod(fields[2]);
            } catch (...) {
                continue;
            }
        }
    }

    return total;
}

}  // namespace

// 1. Record Member Payment
void PaymentManager::recordPayment() {
    cout << "\n========== Record Member Payment ==========\n";

    string memberID = readPaymentText("Enter Member ID: ");

    if (!paymentMemberExists(memberID)) {
        cout << "Member not found!\n";
        return;
    }

    double amount = readPaymentAmount();

    cout << "\nSelect Payment Method:\n";
    cout << "1. Cash\n";
    cout << "2. Card\n";
    cout << "3. Mobile Banking\n";

    int methodChoice;

    cout << "Enter choice: ";

    if (!(cin >> methodChoice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid payment method!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string paymentMethod;

    switch (methodChoice) {
        case 1:
            paymentMethod = "Cash";
            break;

        case 2:
            paymentMethod = "Card";
            break;

        case 3:
            paymentMethod = "Mobile Banking";
            break;

        default:
            cout << "Invalid payment method!\n";
            return;
    }

    string description = readPaymentText("Enter Payment Description: ");

    string paymentDate = getPaymentCurrentDate();
    string paymentID = IDGenerator::generateID("PAY");

    Payment payment(paymentID, memberID, amount, paymentDate, paymentMethod, description);

    if (FileManager::appendRecord(PAYMENT_FILE, payment.toFileString())) {
        cout << "\nPayment recorded successfully!\n";
        cout << "Payment ID: " << paymentID << '\n';
        cout << "Member ID: " << memberID << '\n';
        cout << "Amount: " << fixed << setprecision(2) << amount << '\n';
        cout << "Payment Date: " << paymentDate << '\n';
        cout << "Payment Method: " << paymentMethod << '\n';
        cout << "Description: " << description << '\n';

    } else {
        cout << "Error saving payment!\n";
    }
}

// 2. View All Payments
void PaymentManager::viewAllPayments() const {
    cout << "\n========== All Payment Records ==========\n";

    ifstream file(PAYMENT_FILE);

    if (!file.is_open()) {
        cout << "Unable to open payment file!\n";
        return;
    }

    string line;
    bool found = false;

    cout << left << setw(15) << "Payment ID" << setw(15) << "Member ID" << setw(15) << "Amount"
         << setw(15) << "Date" << setw(20) << "Method"
         << "Description\n";

    cout << string(95, '-') << '\n';

    while (getline(file, line)) {
        vector<string> fields = splitPaymentRecord(line);

        if (fields.size() != 6) {
            continue;
        }

        found = true;

        cout << left << setw(15) << fields[0] << setw(15) << fields[1] << setw(15) << fields[2]
             << setw(15) << fields[3] << setw(20) << fields[4] << fields[5] << '\n';
    }

    if (!found) {
        cout << "No payment records found!\n";
    }
}

// 3. Search Payment by Member ID
void PaymentManager::searchPaymentByMemberID() const {
    cout << "\n========== Search Payment by Member ID ==========\n";

    string memberID = readPaymentText("Enter Member ID: ");

    if (!paymentMemberExists(memberID)) {
        cout << "Member not found!\n";
        return;
    }

    ifstream file(PAYMENT_FILE);

    if (!file.is_open()) {
        cout << "Unable to open payment file!\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(file, line)) {
        vector<string> fields = splitPaymentRecord(line);

        if (fields.size() == 6 && fields[1] == memberID) {
            found = true;

            cout << "\nPayment ID: " << fields[0] << "\nMember ID: " << fields[1]
                 << "\nAmount: " << fields[2] << "\nDate: " << fields[3]
                 << "\nMethod: " << fields[4] << "\nDescription: " << fields[5] << "\n";
        }
    }

    if (!found) {
        cout << "No payment records found for this member!\n";
    }
}

// 4. View Payment History
void PaymentManager::viewPaymentHistory() const {
    cout << "\n========== Member Payment History ==========\n";

    string memberID = readPaymentText("Enter Member ID: ");

    if (!paymentMemberExists(memberID)) {
        cout << "Member not found!\n";
        return;
    }

    ifstream file(PAYMENT_FILE);

    if (!file.is_open()) {
        cout << "Unable to open payment file!\n";
        return;
    }

    string line;
    int totalRecords = 0;
    double totalAmount = 0.0;

    while (getline(file, line)) {
        vector<string> fields = splitPaymentRecord(line);

        if (fields.size() == 6 && fields[1] == memberID) {
            try {
                double amount = stod(fields[2]);

                totalAmount += amount;
                totalRecords++;

                cout << "\nPayment ID: " << fields[0] << "\nAmount: " << fixed << setprecision(2)
                     << amount << "\nDate: " << fields[3] << "\nMethod: " << fields[4]
                     << "\nDescription: " << fields[5] << "\n";

            } catch (...) {
                cout << "Invalid payment amount in record.\n";
            }
        }
    }

    cout << "\n========== Payment History Summary ==========\n";
    cout << "Total Payment Records: " << totalRecords << '\n';
    cout << "Total Paid Amount: " << fixed << setprecision(2) << totalAmount << '\n';
}

// 5. Check Member Due
void PaymentManager::checkMemberDue() const {
    cout << "\n========== Check Member Due ==========\n";

    string memberID = readPaymentText("Enter Member ID: ");

    if (!paymentMemberExists(memberID)) {
        cout << "Member not found!\n";
        return;
    }

    double planPrice = getMemberPlanPrice(memberID);

    if (planPrice < 0) {
        cout << "No active membership or membership plan found!\n";
        return;
    }

    double totalPaid = getMemberTotalPayments(memberID);

    double due = planPrice - totalPaid;

    if (due < 0) {
        due = 0;
    }

    cout << "\nMember ID: " << memberID << '\n';
    cout << "Membership Plan Price: " << fixed << setprecision(2) << planPrice << '\n';

    cout << "Total Payment Recorded: " << fixed << setprecision(2) << totalPaid << '\n';

    cout << "Remaining Due: " << fixed << setprecision(2) << due << '\n';

    if (due == 0) {
        cout << "Payment Status: Paid\n";
    } else {
        cout << "Payment Status: Due\n";
    }
}

// 6. Generate Payment Receipt
void PaymentManager::generatePaymentReceipt() const {
    cout << "\n========== Generate Payment Receipt ==========\n";

    string paymentID = readPaymentText("Enter Payment ID: ");

    ifstream file(PAYMENT_FILE);

    if (!file.is_open()) {
        cout << "Unable to open payment file!\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(file, line)) {
        vector<string> fields = splitPaymentRecord(line);

        if (fields.size() == 6 && fields[0] == paymentID) {
            found = true;

            cout << "\n========================================\n";
            cout << "          GYM PAYMENT RECEIPT\n";
            cout << "========================================\n";

            cout << "Payment ID      : " << fields[0] << '\n';
            cout << "Member ID       : " << fields[1] << '\n';
            cout << "Amount          : " << fields[2] << '\n';
            cout << "Payment Date    : " << fields[3] << '\n';
            cout << "Payment Method  : " << fields[4] << '\n';
            cout << "Description     : " << fields[5] << '\n';

            cout << "========================================\n";
            cout << "       Thank you for your payment!\n";
            cout << "========================================\n";

            break;
        }
    }

    if (!found) {
        cout << "Payment record not found!\n";
    }
}

// 7. Payment Summary
void PaymentManager::paymentSummary() const {
    cout << "\n========== Payment Summary ==========\n";

    ifstream file(PAYMENT_FILE);

    if (!file.is_open()) {
        cout << "Unable to open payment file!\n";
        return;
    }

    string line;

    int totalPayments = 0;
    double totalAmount = 0.0;

    while (getline(file, line)) {
        vector<string> fields = splitPaymentRecord(line);

        if (fields.size() != 6) {
            continue;
        }

        try {
            totalAmount += stod(fields[2]);
            totalPayments++;
        } catch (...) {
            continue;
        }
    }

    cout << "Total Payment Records: " << totalPayments << '\n';

    cout << "Total Collected Amount: " << fixed << setprecision(2) << totalAmount << '\n';
}
