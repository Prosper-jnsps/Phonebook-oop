
#include "FileContactRepository.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <stdexcept>

// Конструктор
FileContactRepository::FileContactRepository(
    const std::string& filename)
    : filename(filename)
{
}

// Загрузка контактов из файла
std::vector<Contact> FileContactRepository::loadFromFile() const
{
    std::ifstream file(filename);

    if (!file.is_open()) {
        if (std::filesystem::exists(filename)) {
            throw std::runtime_error("Cannot open contacts file");
        }
        return {};
    }

    std::size_t count;
    if (!(file >> count)) {
        throw std::runtime_error("Invalid contacts file");
    }

    std::vector<Contact> contacts;

    for (std::size_t i = 0; i < count; ++i) {
        int id;
        std::string firstName, lastName, middleName;
        std::string address, birthDate, email;
        std::size_t phoneCount;

        if (!(file >> id
              >> std::quoted(firstName)
              >> std::quoted(lastName)
              >> std::quoted(middleName)
              >> std::quoted(address)
              >> std::quoted(birthDate)
              >> std::quoted(email)
              >> phoneCount)) {
            throw std::runtime_error("Invalid contact data");
        }

        Contact contact(id, firstName, lastName, email);

        contact.setMiddleName(middleName);
        contact.setAddress(address);
        contact.setBirthDate(birthDate);

        for (std::size_t j = 0; j < phoneCount; ++j) {
            int type;
            std::string number;

            if (!(file >> type >> std::quoted(number))
                || type < 0 || type > 2) {
                throw std::runtime_error("Invalid phone data");
            }

            contact.addPhoneNumber(
                PhoneNumber(number, static_cast<PhoneType>(type))
                );
        }

        contacts.push_back(contact);
    }

    return contacts;
}

// Сохранение контактов в файл
bool FileContactRepository::saveToFile(
    const std::vector<Contact>& contacts) const
{
    std::ofstream file(filename, std::ios::trunc);

    if (!file.is_open()) {
        return false;
    }

    file << contacts.size() << '\n';

    for (const Contact& contact : contacts) {
        file << contact.getId() << '\n'
             << std::quoted(contact.getFirstName()) << '\n'
             << std::quoted(contact.getLastName()) << '\n'
             << std::quoted(contact.getMiddleName()) << '\n'
             << std::quoted(contact.getAddress()) << '\n'
             << std::quoted(contact.getBirthDate()) << '\n'
             << std::quoted(contact.getEmail()) << '\n';

        const auto& phones = contact.getPhoneNumbers();

        file << phones.size() << '\n';

        for (const PhoneNumber& phone : phones) {
            file << static_cast<int>(phone.getType())
            << ' ' << std::quoted(phone.getNumber())
            << '\n';
        }
    }

    file.flush();
    return file.good();
}

// Добавление контакта
bool FileContactRepository::add(const Contact& contact)
{
    auto contacts = loadFromFile();

    if (contact.getPhoneNumbers().empty()) {
        return false;
    }

    for (const Contact& existing : contacts) {
        if (existing.getId() == contact.getId()) {
            return false;
        }
    }

    contacts.push_back(contact);
    return saveToFile(contacts);
}

// Изменение контакта
bool FileContactRepository::update(const Contact& contact)
{
    auto contacts = loadFromFile();

    for (Contact& existing : contacts) {
        if (existing.getId() == contact.getId()) {
            existing = contact;
            return saveToFile(contacts);
        }
    }

    return false;
}

// Удаление контакта
bool FileContactRepository::remove(int id)
{
    auto contacts = loadFromFile();

    auto it = std::remove_if(
        contacts.begin(), contacts.end(),
        [id](const Contact& contact) {
            return contact.getId() == id;
        }
        );

    if (it == contacts.end()) {
        return false;
    }

    contacts.erase(it, contacts.end());
    return saveToFile(contacts);
}

// Получение всех контактов
std::vector<Contact> FileContactRepository::findAll() const
{
    return loadFromFile();
}
