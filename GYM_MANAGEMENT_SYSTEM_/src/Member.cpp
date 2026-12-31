#include "Member.h"

#include <iostream>
#include <sstream>

Member::Member(const std::string& memberID, const std::string& memberName, int memberAge,
               const std::string& memberGender, const std::string& memberPhone,
               const std::string& memberEmail, const std::string& memberAddress,
               const std::string& date)
    : Person(memberID, memberName, memberAge, memberGender, memberPhone, memberEmail),
      address(memberAddress),
      joiningDate(date) {}

void Member::displayInfo() const {
    std::cout << "\nMember ID   : " << id << "\nName        : " << name << "\nAge         : " << age
              << "\nGender      : " << gender << "\nPhone       : " << phone
              << "\nEmail       : " << email << "\nAddress     : " << address
              << "\nJoining Date: " << joiningDate << '\n';
}

std::string Member::toFileString() const {
    std::ostringstream out;
    out << id << '|' << name << '|' << age << '|' << gender << '|' << phone << '|' << email << '|'
        << address << '|' << joiningDate;
    return out.str();
}
