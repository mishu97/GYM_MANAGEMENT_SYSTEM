
#ifndef PAYMENT_H
#define PAYMENT_H

#include <string>
using namespace std;

class Payment {
   private:
    string paymentID;
    string memberID;
    double amount;
    string paymentDate;
    string paymentMethod;
    string description;

   public:
    Payment();

    Payment(string paymentID, string memberID, double amount, string paymentDate,
            string paymentMethod, string description);

    string getPaymentID() const;
    string getMemberID() const;
    double getAmount() const;
    string getPaymentDate() const;
    string getPaymentMethod() const;
    string getDescription() const;

    string toFileString() const;
};

#endif
