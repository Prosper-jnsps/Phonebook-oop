
#pragma once

#include <string>
#include <vector>
#include "PhoneNumber.h"

class Contact
{
private:
    int id;
    std::string firstName;
    std::string lastName;
    std::string middleName;
    std::string address;
    std::string birthDate;
    std::string email;

    std::vector<PhoneNumber> phoneNumbers;

public:
    Contact(int id,
            const std::string& firstName,
            const std::string& lastName,
            const std::string& email);

    int getId() const;
    std::string getFirstName() const;
    std::string getLastName() const;
    std::string getEmail() const;

    void setFirstName(const std::string& value);
    void setLastName(const std::string& value);
    void setMiddleName(const std::string& value);
    void setAddress(const std::string& value);
    void setBirthDate(const std::string& value);
    void setEmail(const std::string& value);

    void addPhoneNumber(const PhoneNumber& phone);

    const std::vector<PhoneNumber>& getPhoneNumbers() const;

    std::string getMiddleName() const;
    std::string getAddress() const;
    std::string getBirthDate() const;

    void setPhoneNumbers(const std::vector<PhoneNumber>& phones);
};
