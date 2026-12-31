#ifndef EQUIPMENT_MANAGER_H
#define EQUIPMENT_MANAGER_H

class EquipmentManager {
   public:
    // Basic Equipment Features
    void addNewEquipment();
    void viewAllEquipment() const;
    void searchEquipmentByID() const;
    void updateEquipment();
    void deleteEquipment();
    void trackEquipmentQuantity() const;
    void addMaintenanceRecord();

    // Advanced Equipment Features
    void viewEquipmentConditionStatus() const;
    void lowStockAlert() const;
    void equipmentUsageReport() const;
    void searchEquipmentByName() const;
    void addPurchaseRecord();
    void viewMaintenanceHistory() const;
    void updateEquipmentStatus();
};

#endif