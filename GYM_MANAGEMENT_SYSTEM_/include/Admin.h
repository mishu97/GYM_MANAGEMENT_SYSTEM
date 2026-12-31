#ifndef ADMIN_H
#define ADMIN_H

#include <string>
using namespace std;

class Admin {
   private:
    string adminID;
    string adminName;
    string username;
    string password;
    string email;
    string phone;
    string role;
    string status;

   public:
    Admin();

    Admin(string id, string name, string user, string pass, string mail, string contact,
          string adminRole, string accountStatus);

    string getAdminID() const;
    string getAdminName() const;
    string getUsername() const;
    string getPassword() const;
    string getEmail() const;
    string getPhone() const;
    string getRole() const;
    string getStatus() const;

    void setAdminID(string id);
    void setAdminName(string name);
    void setUsername(string user);
    void setPassword(string pass);
    void setEmail(string mail);
    void setPhone(string contact);
    void setRole(string adminRole);
    void setStatus(string accountStatus);
};

#endif