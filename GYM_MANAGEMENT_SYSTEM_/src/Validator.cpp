#include "Validator.h"

#include <cctype>

bool Validator::isValidName(const std::string& value) {
    if (value.empty())
        return false;
    for (unsigned char ch : value) {
        if (!(std::isalpha(ch) || std::isspace(ch) || ch == '.' || ch == '-'))
            return false;
    }
    return true;
}

bool Validator::isValidAge(int age) {
    return age >= 16 && age <= 100;
}

bool Validator::isValidPhone(const std::string& phone) {
    if (phone.size() != 11 || phone[0] != '0' || phone[1] != '1')
        return false;
    for (unsigned char ch : phone) {
        if (!std::isdigit(ch))
            return false;
    }
    return true;
}

bool Validator::isValidEmail(const std::string& email) {
    const auto at = email.find('@');
    const auto dot = email.find('.', at == std::string::npos ? 0 : at);
    return at != std::string::npos && at > 0 && dot != std::string::npos && dot > at + 1 &&
           dot + 1 < email.size();
}

bool Validator::isValidPositiveNumber(double value) {
    return value > 0;
}

bool Validator::containsDelimiter(const std::string& value) {
    return value.find('|') != std::string::npos || value.find('\n') != std::string::npos ||
           value.find('\r') != std::string::npos;
}
