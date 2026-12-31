#ifndef MEMBERSHIP_H
#define MEMBERSHIP_H

#include <string>
using namespace std;

class Membership {
   private:
    string planID;
    string planName;
    int durationMonths;
    double price;
    string description;

   public:
    Membership();

    Membership(string planID, string planName, int durationMonths, double price,
               string description);

    string getPlanID() const;
    string getPlanName() const;
    int getDurationMonths() const;
    double getPrice() const;
    string getDescription() const;

    string toFileString() const;
};

#endif