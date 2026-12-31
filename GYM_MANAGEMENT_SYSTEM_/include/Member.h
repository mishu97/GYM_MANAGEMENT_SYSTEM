#ifndef MEMBER_H
#define MEMBER_H

#include <string>

#include "Person.h"

class Member : public Person {
   private:
    std::string address;
    std::string joiningDate;

   public:
    Member() = default;
    Member(const std::string& id, const std::string& name, int age, const std::string& gender,
           const std::string& phone, const std::string& email, const std::string& address,
           const std::string& joiningDate);

    void displayInfo() const override;
    std::string toFileString() const override;
};

#endif
