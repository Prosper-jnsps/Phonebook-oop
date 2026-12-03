
#pragma once

#include <string>
#include <vector>
#include "IContactRepository.h"

class FileContactRepository : public IContactRepository
{
private:
    std::string filename;

    std::vector<Contact> loadFromFile() const;

    bool saveToFile(
        const std::vector<Contact>& contacts) const;

public:
    explicit FileContactRepository(
        const std::string& filename);

    bool add(const Contact& contact) override;

    bool update(const Contact& contact) override;

    bool remove(int id) override;

    std::vector<Contact> findAll() const override;
};
