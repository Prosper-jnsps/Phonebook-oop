
#include "ContactValidator.h"

#include <algorithm>
#include <cctype>
#include <regex>
#include <codecvt>
#include <locale>
#include <stdexcept>
#include <ctime>

bool ContactValidator::validatePhone(const std::string& phone)
{
    // Российские номера
    static const std::regex russianPattern(
        R"(^(?:\+7|8)(?:[0-9]{10}|\([0-9]{3}\)[0-9]{7}|\([0-9]{3}\)[0-9]{3}-[0-9]{2}-[0-9]{2})$)"
        );

    // Международные номера: + и от 8 до 15 цифр
    static const std::regex internationalPattern(
        R"(^\+[1-9][0-9]{7,14}$)"
        );

    if (std::regex_match(phone, russianPattern)) {
        return true;
    }

    // Сохраняем строгую проверку российских номеров
    if (phone.rfind("+7", 0) == 0) {
        return false;
    }

    return std::regex_match(phone, internationalPattern);
}


std::string ContactValidator::normalizeEmail(
    const std::string& email)
{
    std::string result = email;

    result.erase(
        std::remove_if(result.begin(), result.end(),
                       [](unsigned char ch) {
                           return std::isspace(ch) != 0;
                       }),
        result.end()
        );

    return result;
}

bool ContactValidator::validateEmail(const std::string& email)
{
    static const std::regex pattern(
        R"(^[A-Za-z0-9]+@[A-Za-z0-9]+(?:\.[A-Za-z0-9]+)+$)"
        );

    return std::regex_match(
        normalizeEmail(email), pattern
        );
}

std::string ContactValidator::normalizeName(
    const std::string& name)
{
    auto isSpace = [](unsigned char ch) {
        return std::isspace(ch) != 0;
    };

    auto first = std::find_if_not(
        name.begin(), name.end(), isSpace);

    if (first == name.end()) {
        return "";
    }

    auto last = std::find_if_not(
                    name.rbegin(), name.rend(), isSpace).base();

    return std::string(first, last);
}

bool ContactValidator::validateName(
    const std::string& name)
{
    std::string normalized = normalizeName(name);

    if (normalized.empty()) {
        return false;
    }

    static const std::wregex pattern(
        LR"(^[A-Za-zА-Яа-яЁё](?:[A-Za-zА-Яа-яЁё0-9 -]*[A-Za-zА-Яа-яЁё0-9])?$)"
        );

    try {
        std::wstring_convert<
            std::codecvt_utf8_utf16<wchar_t>> converter;

        std::wstring wideName =
            converter.from_bytes(normalized);

        return std::regex_match(wideName, pattern);
    }
    catch (const std::range_error&) {
        return false;
    }
}

bool ContactValidator::validateBirthDate(
    const std::string& date)
{
    static const std::regex pattern(
        R"(^([0-9]{2})\.([0-9]{2})\.([0-9]{4})$)"
        );

    std::smatch match;

    if (!std::regex_match(date, match, pattern)) {
        return false;
    }

    int day = std::stoi(match[1].str());
    int month = std::stoi(match[2].str());
    int year = std::stoi(match[3].str());

    if (year < 1 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    // Проверка високосного года
    bool leapYear =
        (year % 400 == 0) ||
        (year % 4 == 0 && year % 100 != 0);

    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (leapYear) {
        daysInMonth[1] = 29;
    }

    if (day > daysInMonth[month - 1]) {
        return false;
    }

    // Получение текущей даты
    std::time_t now = std::time(nullptr);
    std::tm* today = std::localtime(&now);

    if (today == nullptr) {
        return false;
    }

    int currentYear = today->tm_year + 1900;
    int currentMonth = today->tm_mon + 1;
    int currentDay = today->tm_mday;

    // Дата рождения должна быть раньше текущей
    if (year != currentYear) {
        return year < currentYear;
    }

    if (month != currentMonth) {
        return month < currentMonth;
    }

    return day < currentDay;
}
