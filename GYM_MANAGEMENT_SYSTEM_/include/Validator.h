#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <string>

class Validator {
   public:
    static bool isValidName(const std::string& value);
    static bool isValidAge(int age);
    static bool isValidPhone(const std::string& phone);
    static bool isValidEmail(const std::string& email);
    static bool isValidPositiveNumber(double value);
    static bool containsDelimiter(const std::string& value);
};

#endif
