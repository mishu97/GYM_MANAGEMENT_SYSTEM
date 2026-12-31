#include "Person.h"

Person::Person(const std::string& personID, const std::string& personName, int personAge,
               const std::string& personGender, const std::string& personPhone,
               const std::string& personEmail)
    : id(personID),
      name(personName),
      age(personAge),
      gender(personGender),
      phone(personPhone),
      email(personEmail) {}

std::string Person::getID() const {
    return id;
}
std::string Person::getName() const {
    return name;
}
