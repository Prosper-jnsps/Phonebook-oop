
#pragma once

#include <QString>
#include <vector>

#include "IContactRepository.h"

class PostgresContactRepository : public IContactRepository
{
private:
    // Имя подключения к базе данных
    QString connectionName;

public:
    explicit PostgresContactRepository(
        const QString& connectionName
        );

    // Добавление контакта
    bool add(const Contact& contact) override;

    // Изменение контакта
    bool update(const Contact& contact) override;

    // Удаление контакта
    bool remove(int id) override;

    // Получение всех контактов
    std::vector<Contact> findAll() const override;
};
