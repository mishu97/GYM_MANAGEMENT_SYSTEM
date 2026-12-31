#ifndef PERSON_H
#define PERSON_H

#include <string>

class Person {
   protected:
    std::string id;
    std::string name;
    int age{};
    std::string gender;
    std::string phone;
    std::string email;

   public:
    Person() = default;
    Person(const std::string& id, const std::string& name, int age, const std::string& gender,
           const std::string& phone, const std::string& email);
    virtual ~Person() = default;

    std::string getID() const;
    std::string getName() const;

    virtual void displayInfo() const = 0;
    virtual std::string toFileString() const = 0;
};

#endif
