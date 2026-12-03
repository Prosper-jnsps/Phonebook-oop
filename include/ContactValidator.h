
#pragma once

#include <string>

class ContactValidator
{
public:
    static bool validatePhone(const std::string& phone);
    static bool validateEmail(const std::string& email);

    static std::string normalizeEmail(const std::string& email);

    static bool validateName(const std::string& name);
    static std::string normalizeName(const std::string& name);

    static bool validateBirthDate(const std::string& date);
};
