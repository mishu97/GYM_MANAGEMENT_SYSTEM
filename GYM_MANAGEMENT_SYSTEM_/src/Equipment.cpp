#include "Equipment.h"

Equipment::Equipment() {
    equipmentID = "";
    equipmentName = "";
    category = "";
    quantity = 0;
    purchasePrice = 0.0;
    purchaseDate = "";
    condition = "Good";
    status = "Active";
}

Equipment::Equipment(string equipmentID, string equipmentName, string category, int quantity,
                     double purchasePrice, string purchaseDate, string condition, string status) {
    this->equipmentID = equipmentID;
    this->equipmentName = equipmentName;
    this->category = category;
    this->quantity = quantity;
    this->purchasePrice = purchasePrice;
    this->purchaseDate = purchaseDate;
    this->condition = condition;
    this->status = status;
}

string Equipment::getEquipmentID() const {
    return equipmentID;
}

string Equipment::getEquipmentName() const {
    return equipmentName;
}

string Equipment::getCategory() const {
    return category;
}

int Equipment::getQuantity() const {
    return quantity;
}

double Equipment::getPurchasePrice() const {
    return purchasePrice;
}

string Equipment::getPurchaseDate() const {
    return purchaseDate;
}

string Equipment::getCondition() const {
    return condition;
}

string Equipment::getStatus() const {
    return status;
}

void Equipment::setEquipmentName(const string& name) {
    equipmentName = name;
}

void Equipment::setCategory(const string& category) {
    this->category = category;
}

void Equipment::setQuantity(int quantity) {
    this->quantity = quantity;
}

void Equipment::setPurchasePrice(double price) {
    purchasePrice = price;
}

void Equipment::setPurchaseDate(const string& date) {
    purchaseDate = date;
}

void Equipment::setCondition(const string& condition) {
    this->condition = condition;
}

void Equipment::setStatus(const string& status) {
    this->status = status;
}

string Equipment::toFileString() const {
    return equipmentID + "|" + equipmentName + "|" + category + "|" + to_string(quantity) + "|" +
           to_string(purchasePrice) + "|" + purchaseDate + "|" + condition + "|" + status;
}