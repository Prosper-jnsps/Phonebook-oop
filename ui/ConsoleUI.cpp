
#include "ConsoleUI.h"

#include <iostream>
#include <string>
#include <exception>
#include <algorithm>
ConsoleUI::ConsoleUI(ContactService& service)
    : service(service)
{
}

// Вывод списка контактов

void ConsoleUI::printContacts(
    const std::vector<Contact>& contacts) const
{
    if (contacts.empty()) {
        std::cout << "Контакты не найдены.\n";
        return;
    }

    // Полный список для определения номеров
    const auto allContacts = service.getAllContacts();

    for (const Contact& contact : contacts) {

        std::size_t displayNumber = 0;

        for (std::size_t i = 0;
             i < allContacts.size(); ++i) {

            if (allContacts[i].getId() == contact.getId()) {
                displayNumber = i + 1;
                break;
            }
        }

        if (displayNumber == 0) {
            continue;
        }

        std::cout
            << "\nНомер: " << displayNumber
            << "\nИмя: " << contact.getFirstName()
            << "\nФамилия: " << contact.getLastName()
            << "\nОтчество: " << contact.getMiddleName()
            << "\nEmail: " << contact.getEmail()
            << "\nТелефоны:\n";

        for (const PhoneNumber& phone :
             contact.getPhoneNumbers()) {

            std::cout << "  "
                      << phone.getNumber() << '\n';
        }

        std::cout << "------------------------\n";
    }
}


// Показать все контакты
void ConsoleUI::showContacts() const
{
    printContacts(service.getAllContacts());
}

// Поиск контактов
void ConsoleUI::searchContacts() const
{
    std::string query;

    std::cout << "Введите запрос: ";
    if (!std::getline(std::cin, query)) {
        return;
    }

    printContacts(service.searchContacts(query));
}

// Сортировка контактов
void ConsoleUI::sortContacts() const
{
    std::string field;

    std::cout << "Поле сортировки "
                 "(id, firstName, lastName, email): ";

    if (!std::getline(std::cin, field)) {
        return;
    }

    printContacts(service.sortContacts(field));
}


void ConsoleUI::addContact() const
{
    std::string firstName;
    std::string lastName;
    std::string middleName;
    std::string address;
    std::string birthDate;
    std::string email;

    std::cout << "\n===== ДОБАВЛЕНИЕ КОНТАКТА =====\n";

    std::cout << "Имя: ";
    std::getline(std::cin, firstName);

    std::cout << "Фамилия: ";
    std::getline(std::cin, lastName);

    std::cout << "Отчество (необязательно): ";
    std::getline(std::cin, middleName);

    std::cout << "Адрес (необязательно): ";
    std::getline(std::cin, address);

    std::cout << "Дата рождения (ДД.ММ.ГГГГ, необязательно): ";
    std::getline(std::cin, birthDate);

    std::cout << "Email: ";
    std::getline(std::cin, email);

    // Генерация нового идентификатора
    int newId = 1;

    for (const Contact& contact :
         service.getAllContacts()) {
        newId = std::max(newId, contact.getId() + 1);
    }

    Contact contact(newId, firstName, lastName, email);

    contact.setMiddleName(middleName);
    contact.setAddress(address);
    contact.setBirthDate(birthDate);

    // Добавление телефонных номеров
    while (true) {
        std::string number;
        std::string typeChoice;

        std::cout << "\nНомер телефона: ";
        std::getline(std::cin, number);

        std::cout
            << "Тип телефона:\n"
            << "1. Домашний\n"
            << "2. Рабочий\n"
            << "3. Служебный\n"
            << "Выберите тип: ";

        std::getline(std::cin, typeChoice);

        PhoneType type;

        if (typeChoice == "1") {
            type = PhoneType::Home;
        }
        else if (typeChoice == "2") {
            type = PhoneType::Work;
        }
        else if (typeChoice == "3") {
            type = PhoneType::Service;
        }
        else {
            std::cout << "Неверный тип телефона. "
                         "Повторите ввод.\n";
            continue;
        }

        contact.addPhoneNumber(
            PhoneNumber(number, type)
            );

        std::string answer;

        std::cout << "Добавить ещё номер? (1 - да, 0 - нет): ";
        std::getline(std::cin, answer);

        if (answer != "1") {
            break;
        }
    }

    // Проверка и сохранение
    if (service.addContact(contact)) {
        std::cout << "\nКонтакт успешно добавлен!\n";
    }
    else {
        std::cout << "\nОшибка! Проверьте введённые данные.\n";
        std::cout << "Контакт не сохранён.\n";
    }
}


void ConsoleUI::editContact() const
{
    auto contacts = service.getAllContacts();

    if (contacts.empty()) {
        std::cout << "Справочник пуст.\n";
        return;
    }

    std::cout << "\n===== ИЗМЕНЕНИЕ КОНТАКТА =====\n";


    for (std::size_t i = 0; i < contacts.size(); ++i) {
        const Contact& c = contacts[i];

        std::cout << "Номер: " << i + 1
                  << " - " << c.getFirstName()
                  << " " << c.getLastName() << '\n';
    }


    std::string idInput;
    std::cout << "\nВведите ID контакта: ";

    if (!std::getline(std::cin, idInput)) {
        return;
    }

    for (std::size_t i = 0; i < contacts.size(); ++i) {
        const Contact& current = contacts[i];

        if (std::to_string(i + 1) != idInput) {
            continue;
        }

        Contact updated = current;

        std::cout
            << "\nНажмите Enter, чтобы оставить старое значение.\n"
            << "Для очистки необязательного поля введите -\n";

        // Ввод нового значения поля
        auto askField = [](
                            const std::string& label,
                            const std::string& oldValue,
                            bool optional) -> std::string
        {
            std::string value;

            std::cout << label << " [" << oldValue << "]: ";
            std::getline(std::cin, value);

            if (value.empty()) {
                return oldValue;
            }

            if (optional && value == "-") {
                return "";
            }

            return value;
        };

        // Изменение основных данных
        updated.setFirstName(
            askField("Имя", current.getFirstName(), false)
            );

        updated.setLastName(
            askField("Фамилия", current.getLastName(), false)
            );

        updated.setMiddleName(
            askField("Отчество", current.getMiddleName(), true)
            );

        updated.setAddress(
            askField("Адрес", current.getAddress(), true)
            );

        updated.setBirthDate(
            askField("Дата рождения",
                     current.getBirthDate(), true)
            );

        updated.setEmail(
            askField("Email", current.getEmail(), false)
            );

        // Изменение телефонных номеров
        std::string answer;

        std::cout
            << "\nЗаменить телефонные номера? "
            << "(1 - да, 0 - нет): ";

        std::getline(std::cin, answer);

        if (answer == "1") {
            std::vector<PhoneNumber> newPhones;

            while (true) {
                std::string number;
                std::string typeChoice;

                std::cout << "\nНовый номер: ";
                if (!std::getline(std::cin, number)) {
                    return;
                }

                std::cout
                    << "Тип телефона:\n"
                    << "1. Домашний\n"
                    << "2. Рабочий\n"
                    << "3. Служебный\n"
                    << "Выберите тип: ";

                if (!std::getline(std::cin, typeChoice)) {
                    return;
                }

                PhoneType type;

                if (typeChoice == "1") {
                    type = PhoneType::Home;
                }
                else if (typeChoice == "2") {
                    type = PhoneType::Work;
                }
                else if (typeChoice == "3") {
                    type = PhoneType::Service;
                }
                else {
                    std::cout << "Неверный тип.\n";
                    continue;
                }

                newPhones.emplace_back(number, type);

                std::cout
                    << "Добавить ещё номер? "
                    << "(1 - да, 0 - нет): ";

                if (!std::getline(std::cin, answer)) {
                    return;
                }

                if (answer != "1") {
                    break;
                }
            }

            updated.setPhoneNumbers(newPhones);
        }

        // Проверка данных и сохранение
        if (service.updateContact(updated)) {
            std::cout
                << "\nКонтакт успешно изменён!\n";
        }
        else {
            std::cout
                << "\nОшибка! Проверьте данные.\n"
                << "Изменения не сохранены.\n";
        }

        return;
    }

    std::cout << "Контакт с таким ID не найден.\n";
}


void ConsoleUI::deleteContact() const
{
    auto contacts = service.getAllContacts();

    if (contacts.empty()) {
        std::cout << "Справочник пуст.\n";
        return;
    }

    std::cout << "\n===== УДАЛЕНИЕ КОНТАКТА =====\n";

    // Отображение списка контактов

    for (std::size_t i = 0; i < contacts.size(); ++i) {
        const Contact& contact = contacts[i];

        std::cout << "Номер: " << i + 1
                  << " - " << contact.getFirstName()
                  << " " << contact.getLastName() << '\n';
    }


    std::string idInput;

    std::cout << "\nВведите номер контакта: ";

    if (!std::getline(std::cin, idInput)) {
        return;
    }

    // Поиск контакта по ID
    for (std::size_t i = 0; i < contacts.size(); ++i) {
        const Contact& contact = contacts[i];

        if (std::to_string(i + 1) != idInput) {
            continue;
        }

        std::cout << "\nВы хотите удалить контакт:\n"
                  << contact.getFirstName() << " "
                  << contact.getLastName() << "?\n";

        std::cout
            << "1. Да, удалить\n"
            << "0. Отмена\n"
            << "Ваш выбор: ";

        std::string confirmation;

        if (!std::getline(std::cin, confirmation)) {
            return;
        }

        if (confirmation != "1") {
            std::cout << "Удаление отменено.\n";
            return;
        }

        // Удаление контакта
        if (service.removeContact(contact.getId())) {
            std::cout
                << "\nКонтакт успешно удалён!\n";
        }
        else {
            std::cout
                << "\nОшибка при удалении контакта.\n";
        }

        return;
    }

    std::cout << "Контакт с таким ID не найден.\n";

}

// Главное меню
void ConsoleUI::run()
{
    while (true) {

        std::cout
            << "\n===== ТЕЛЕФОННЫЙ СПРАВОЧНИК =====\n"
            << "1. Добавить контакт\n"
            << "2. Показать все контакты\n"
            << "3. Найти контакт\n"
            << "4. Изменить контакт\n"
            << "5. Удалить контакт\n"
            << "6. Сортировать контакты\n"
            << "0. Выход\n"
            << "Выберите действие: ";

        std::string choice;

        if (!std::getline(std::cin, choice)) {
            return;
        }

        try {



            if (choice == "1") {
                addContact();
            }
            else if (choice == "2") {
                showContacts();
            }
            else if (choice == "3") {
                searchContacts();
            }
            else if (choice == "4") {
                editContact();
            }
            else if (choice == "5") {
                deleteContact();
            }
            else if (choice == "6") {
                sortContacts();
            }
            else if (choice == "0") {
                std::cout << "До свидания!\n";
                return;
            }
            else {
                std::cout << "Неверный выбор.\n";
            }



        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << '\n';
        }
    }
}
