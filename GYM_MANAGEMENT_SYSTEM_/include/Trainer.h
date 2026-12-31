#ifndef TRAINER_H
#define TRAINER_H

#include <string>

#include "Person.h"

class Trainer : public Person {
   private:
    std::string specialization;
    int experience{};
    double salary{};

   public:
    Trainer() = default;
    Trainer(const std::string& id, const std::string& name, int age, const std::string& gender,
            const std::string& phone, const std::string& email, const std::string& specialization,
            int experience, double salary);

    void displayInfo() const override;
    std::string toFileString() const override;
};

#endif
