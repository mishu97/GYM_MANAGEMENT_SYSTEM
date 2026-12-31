
#include "Payment.h"

Payment::Payment() {
    paymentID = "";
    memberID = "";
    amount = 0.0;
    paymentDate = "";
    paymentMethod = "";
    description = "";
}

Payment::Payment(string paymentID, string memberID, double amount, string paymentDate,
                 string paymentMethod, string description) {
    this->paymentID = paymentID;
    this->memberID = memberID;
    this->amount = amount;
    this->paymentDate = paymentDate;
    this->paymentMethod = paymentMethod;
    this->description = description;
}

string Payment::getPaymentID() const {
    return paymentID;
}

string Payment::getMemberID() const {
    return memberID;
}

double Payment::getAmount() const {
    return amount;
}

string Payment::getPaymentDate() const {
    return paymentDate;
}

string Payment::getPaymentMethod() const {
    return paymentMethod;
}

string Payment::getDescription() const {
    return description;
}

string Payment::toFileString() const {
    return paymentID + "|" + memberID + "|" + to_string(amount) + "|" + paymentDate + "|" +
           paymentMethod + "|" + description;
}
