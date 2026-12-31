#ifndef ADMIN_MANAGER_H
#define ADMIN_MANAGER_H

#include "Admin.h"

class AdminManager {
   public:
    void createAdminAccount() const;
    bool adminLogin() const;
    void viewAdminProfile() const;
    void updateAdminProfile() const;
    void changePassword() const;
    void forgotPassword() const;
    void viewAllAdminAccounts() const;
    void searchAdminByID() const;
    void updateAdminRole() const;
    void updateAdminStatus() const;
    void deleteAdminAccount() const;
    void viewAdminLoginHistory() const;
    void adminLogout() const;
};

#endif