#include "Membership.h"

Membership::Membership() {
    planID = "";
    planName = "";
    durationMonths = 0;
    price = 0.0;
    description = "";
}

Membership::Membership(string planID, string planName, int durationMonths, double price,
                       string description) {
    this->planID = planID;
    this->planName = planName;
    this->durationMonths = durationMonths;
    this->price = price;
    this->description = description;
}

string Membership::getPlanID() const {
    return planID;
}

string Membership::getPlanName() const {
    return planName;
}

int Membership::getDurationMonths() const {
    return durationMonths;
}

double Membership::getPrice() const {
    return price;
}

string Membership::getDescription() const {
    return description;
}

string Membership::toFileString() const {
    return planID + "|" + planName + "|" + to_string(durationMonths) + "|" + to_string(price) +
           "|" + description;
}