
#pragma once

#include <string>

enum class PhoneType {
    Home,
    Work,
    Service
};

class PhoneNumber
{
private:
    std::string number;
    PhoneType type;

public:
    PhoneNumber(const std::string& number, PhoneType type)
        : number(number), type(type)
    {
    }

    std::string getNumber() const
    {
        return number;
    }

    PhoneType getType() const
    {
        return type;
    }

    void setNumber(const std::string& newNumber)
    {
        number = newNumber;
    }

    void setType(PhoneType newType)
    {
        type = newType;
    }
};


