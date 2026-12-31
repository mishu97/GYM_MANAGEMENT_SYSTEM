#include "Trainer.h"

#include <iostream>
#include <sstream>

Trainer::Trainer(const std::string& trainerID, const std::string& trainerName, int trainerAge,
                 const std::string& trainerGender, const std::string& trainerPhone,
                 const std::string& trainerEmail, const std::string& trainerSpecialization,
                 int trainerExperience, double trainerSalary)
    : Person(trainerID, trainerName, trainerAge, trainerGender, trainerPhone, trainerEmail),
      specialization(trainerSpecialization),
      experience(trainerExperience),
      salary(trainerSalary) {}

void Trainer::displayInfo() const {
    std::cout << "\nTrainer ID    : " << id << "\nName          : " << name
              << "\nAge           : " << age << "\nGender        : " << gender
              << "\nPhone         : " << phone << "\nEmail         : " << email
              << "\nSpecialization: " << specialization << "\nExperience    : " << experience
              << " years"
              << "\nSalary        : " << salary << '\n';
}

std::string Trainer::toFileString() const {
    std::ostringstream out;
    out << id << '|' << name << '|' << age << '|' << gender << '|' << phone << '|' << email << '|'
        << specialization << '|' << experience << '|' << salary;
    return out.str();
}
