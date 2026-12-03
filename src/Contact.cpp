
#include "Contact.h"

Contact::Contact(int id,
                 const std::string& firstName,
                 const std::string& lastName,
                 const std::string& email)
    : id(id),
    firstName(firstName),
    lastName(lastName),
    email(email)
{
}

int Contact::getId() const
{
    return id;
}

std::string Contact::getFirstName() const
{
    return firstName;
}

std::string Contact::getLastName() const
{
    return lastName;
}

std::string Contact::getEmail() const
{
    return email;
}

void Contact::setFirstName(const std::string& value)
{
    firstName = value;
}

void Contact::setLastName(const std::string& value)
{
    lastName = value;
}

void Contact::setMiddleName(const std::string& value)
{
    middleName = value;
}

void Contact::setAddress(const std::string& value)
{
    address = value;
}

void Contact::setBirthDate(const std::string& value)
{
    birthDate = value;
}

void Contact::setEmail(const std::string& value)
{
    email = value;
}

void Contact::addPhoneNumber(const PhoneNumber& phone)
{
    phoneNumbers.push_back(phone);
}

const std::vector<PhoneNumber>& Contact::getPhoneNumbers() const
{
    return phoneNumbers;
}


std::string Contact::getMiddleName() const
{
    return middleName;
}

std::string Contact::getAddress() const
{
    return address;
}

std::string Contact::getBirthDate() const
{
    return birthDate;
}


void Contact::setPhoneNumbers(
    const std::vector<PhoneNumber>& phones)
{
    phoneNumbers = phones;
}

