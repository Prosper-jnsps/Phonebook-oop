
#pragma once

#include <vector>
#include "Contact.h"

class IContactRepository
{
public:
    virtual ~IContactRepository() = default;

    virtual bool add(const Contact& contact) = 0;

    virtual bool update(const Contact& contact) = 0;

    virtual bool remove(int id) = 0;

    virtual std::vector<Contact> findAll() const = 0;
};
