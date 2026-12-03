
#pragma once

#include <vector>
#include "ContactService.h"

class ConsoleUI
{
private:
    ContactService& service;

    void showContacts() const;
    void searchContacts() const;
    void sortContacts() const;

    void printContacts(
        const std::vector<Contact>& contacts) const;

    void addContact() const;
    void editContact() const;
    void deleteContact() const;

public:
    explicit ConsoleUI(ContactService& service);

    void run();
};
