#include "Admin.h"

Admin::Admin() {
    adminID = "";
    adminName = "";
    username = "";
    password = "";
    email = "";
    phone = "";
    role = "Admin";
    status = "Active";
}

Admin::Admin(string id, string name, string user, string pass, string mail, string contact,
             string adminRole, string accountStatus) {
    adminID = id;
    adminName = name;
    username = user;
    password = pass;
    email = mail;
    phone = contact;
    role = adminRole;
    status = accountStatus;
}

string Admin::getAdminID() const {
    return adminID;
}

string Admin::getAdminName() const {
    return adminName;
}

string Admin::getUsername() const {
    return username;
}

string Admin::getPassword() const {
    return password;
}

string Admin::getEmail() const {
    return email;
}

string Admin::getPhone() const {
    return phone;
}

string Admin::getRole() const {
    return role;
}

string Admin::getStatus() const {
    return status;
}

void Admin::setAdminID(string id) {
    adminID = id;
}

void Admin::setAdminName(string name) {
    adminName = name;
}

void Admin::setUsername(string user) {
    username = user;
}

void Admin::setPassword(string pass) {
    password = pass;
}

void Admin::setEmail(string mail) {
    email = mail;
}

void Admin::setPhone(string contact) {
    phone = contact;
}

void Admin::setRole(string adminRole) {
    role = adminRole;
}

void Admin::setStatus(string accountStatus) {
    status = accountStatus;
}
