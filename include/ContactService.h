
#pragma once

#include <vector>
#include "Contact.h"
#include "IContactRepository.h"
#include <string>

class ContactService
{
private:
    IContactRepository& repository;

    bool prepareContact(Contact& contact) const;

public:
    explicit ContactService(IContactRepository& repository);

    bool addContact(Contact contact);
    bool updateContact(Contact contact);
    bool removeContact(int id);

    std::vector<Contact> getAllContacts() const;

    std::vector<Contact> searchContacts(
        const std::string& query) const;

    std::vector<Contact> sortContacts(
        const std::string& field) const;
};
