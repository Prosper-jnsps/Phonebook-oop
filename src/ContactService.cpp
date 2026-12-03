
#include "ContactService.h"
#include "ContactValidator.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <codecvt>
#include <locale>
// Конструктор
ContactService::ContactService(
    IContactRepository& repository)
    : repository(repository)
{
}

// Проверка и нормализация данных
bool ContactService::prepareContact(Contact& contact) const
{
    contact.setFirstName(
        ContactValidator::normalizeName(
            contact.getFirstName())
        );

    contact.setLastName(
        ContactValidator::normalizeName(
            contact.getLastName())
        );

    contact.setMiddleName(
        ContactValidator::normalizeName(
            contact.getMiddleName())
        );

    contact.setEmail(
        ContactValidator::normalizeEmail(
            contact.getEmail())
        );

    // Обязательные поля
    if (!ContactValidator::validateName(
            contact.getFirstName()) ||
        !ContactValidator::validateName(
            contact.getLastName()) ||
        !ContactValidator::validateEmail(
            contact.getEmail())) {
        return false;
    }

    // Необязательное отчество
    if (!contact.getMiddleName().empty() &&
        !ContactValidator::validateName(
            contact.getMiddleName())) {
        return false;
    }

    // Необязательная дата рождения
    if (!contact.getBirthDate().empty() &&
        !ContactValidator::validateBirthDate(
            contact.getBirthDate())) {
        return false;
    }

    // Хотя бы один номер телефона
    if (contact.getPhoneNumbers().empty()) {
        return false;
    }

    for (const PhoneNumber& phone :
         contact.getPhoneNumbers()) {
        if (!ContactValidator::validatePhone(
                phone.getNumber())) {
            return false;
        }
    }

    return true;
}

// Добавление контакта
bool ContactService::addContact(Contact contact)
{
    if (!prepareContact(contact)) {
        return false;
    }

    return repository.add(contact);
}

// Изменение контакта
bool ContactService::updateContact(Contact contact)
{
    if (!prepareContact(contact)) {
        return false;
    }

    return repository.update(contact);
}

// Удаление контакта
bool ContactService::removeContact(int id)
{
    return repository.remove(id);
}

// Получение всех контактов
std::vector<Contact> ContactService::getAllContacts() const
{
    return repository.findAll();
}


namespace {

// Приведение латинских букв к нижнему регистру

std::string toLowerUtf8(const std::string& text)
{
    std::wstring_convert<
        std::codecvt_utf8_utf16<wchar_t>> converter;

    std::wstring result = converter.from_bytes(text);

    for (wchar_t& ch : result) {

        // Английские заглавные буквы
        if (ch >= L'A' && ch <= L'Z') {
            ch = ch - L'A' + L'a';
        }

        // Русские заглавные буквы
        else if (ch >= L'А' && ch <= L'Я') {
            ch = ch - L'А' + L'а';
        }

        // Буква Ё
        else if (ch == L'Ё') {
            ch = L'ё';
        }
    }

    return converter.to_bytes(result);
}

bool containsText(const std::string& text,
                  const std::string& query)
{
    return toLowerUtf8(text).find(
               toLowerUtf8(query)) != std::string::npos;
}

}

// Поиск контактов по нескольким полям
std::vector<Contact> ContactService::searchContacts(
    const std::string& query) const
{
    std::vector<Contact> results;

    if (query.empty()) {
        return results;
    }

    auto contacts = repository.findAll();

    for (const Contact& contact : contacts) {

        bool found =
            containsText(contact.getFirstName(), query) ||
            containsText(contact.getLastName(), query) ||
            containsText(contact.getMiddleName(), query) ||
            containsText(contact.getEmail(), query) ||
            containsText(contact.getAddress(), query);

        // Поиск по телефонным номерам
        for (const PhoneNumber& phone :
             contact.getPhoneNumbers()) {
            if (containsText(phone.getNumber(), query)) {
                found = true;
                break;
            }
        }

        if (found) {
            results.push_back(contact);
        }
    }

    return results;
}

// Сортировка контактов по выбранному полю
std::vector<Contact> ContactService::sortContacts(
    const std::string& field) const
{
    auto contacts = repository.findAll();

    if (field != "id" &&
        field != "firstName" &&
        field != "lastName" &&
        field != "email") {
        throw std::invalid_argument(
            "Unsupported sort field");
    }

    std::stable_sort(
        contacts.begin(), contacts.end(),
        [&field](const Contact& a, const Contact& b) {

            if (field == "id") {
                return a.getId() < b.getId();
            }

            std::string first;
            std::string second;

            if (field == "firstName") {
                first = a.getFirstName();
                second = b.getFirstName();
            }
            else if (field == "lastName") {
                first = a.getLastName();
                second = b.getLastName();
            }
            else {
                first = a.getEmail();
                second = b.getEmail();
            }

            return  toLowerUtf8(first) <
                    toLowerUtf8(second);
        }
        );

    return contacts;
}
