#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include <string>
using namespace std;

class Equipment {
   private:
    string equipmentID;
    string equipmentName;
    string category;
    int quantity;
    double purchasePrice;
    string purchaseDate;
    string condition;
    string status;

   public:
    Equipment();

    Equipment(string equipmentID, string equipmentName, string category, int quantity,
              double purchasePrice, string purchaseDate, string condition, string status);

    string getEquipmentID() const;
    string getEquipmentName() const;
    string getCategory() const;
    int getQuantity() const;
    double getPurchasePrice() const;
    string getPurchaseDate() const;
    string getCondition() const;
    string getStatus() const;

    void setEquipmentName(const string& name);
    void setCategory(const string& category);
    void setQuantity(int quantity);
    void setPurchasePrice(double price);
    void setPurchaseDate(const string& date);
    void setCondition(const string& condition);
    void setStatus(const string& status);

    string toFileString() const;
};

#endif