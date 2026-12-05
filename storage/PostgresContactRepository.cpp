
#include "PostgresContactRepository.h"

#include <QDate>
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

#include <stdexcept>
#include <unordered_map>

// Вспомогательные функции
namespace {

// Преобразование строки C++ в QString
QString toQString(const std::string& value)
{
    return QString::fromStdString(value);
}

// Преобразование QString в строку C++
std::string toString(const QVariant& value)
{
    return value.toString().toUtf8().toStdString();
}

// Подготовка даты для PostgreSQL
QString toDatabaseDate(const Contact& contact)
{
    if (contact.getBirthDate().empty()) {
        return "";
    }

    QDate date = QDate::fromString(
        toQString(contact.getBirthDate()),
        "dd.MM.yyyy"
        );

    return date.toString(Qt::ISODate);
}

// Передача данных контакта SQL-запросу
void bindContact(QSqlQuery& query,
                 const Contact& contact)
{
    query.bindValue(":id", contact.getId());
    query.bindValue(
        ":first", toQString(contact.getFirstName()));
    query.bindValue(
        ":last", toQString(contact.getLastName()));
    query.bindValue(
        ":middle", toQString(contact.getMiddleName()));
    query.bindValue(
        ":address", toQString(contact.getAddress()));
    query.bindValue(
        ":birth", toDatabaseDate(contact));
    query.bindValue(
        ":email", toQString(contact.getEmail()));
}

// Добавление телефонных номеров
bool insertPhones(QSqlDatabase& db,
                  const Contact& contact)
{
    QSqlQuery query(db);

    if (!query.prepare(
            "INSERT INTO phone_numbers "
            "(contact_id, number, phone_type) "
            "VALUES (:contact_id, :number, :phone_type)"
            )) {
        qWarning() << query.lastError().text();
        return false;
    }

    for (const PhoneNumber& phone :
         contact.getPhoneNumbers())
    {
        query.bindValue(
            ":contact_id", contact.getId());

        query.bindValue(
            ":number", toQString(phone.getNumber()));

        query.bindValue(
            ":phone_type",
            static_cast<int>(phone.getType()));

        if (!query.exec()) {
            qWarning() << "Phone insert error:"
                       << query.lastError().text();
            return false;
        }
    }

    return true;
}

} // namespace


// Конструктор
PostgresContactRepository::PostgresContactRepository(
    const QString& connectionName
    )
    : connectionName(connectionName)
{
}


// Добавление контакта
bool PostgresContactRepository::add(
    const Contact& contact)
{
    QSqlDatabase db =
        QSqlDatabase::database(connectionName, false);

    if (!db.isValid() || !db.isOpen()) {
        qWarning() << "PostgreSQL connection unavailable";
        return false;
    }

    if (!db.transaction()) {
        qWarning() << db.lastError().text();
        return false;
    }

    QSqlQuery query(db);

    bool prepared = query.prepare(
        "INSERT INTO contacts "
        "(id, first_name, last_name, middle_name, "
        "address, birth_date, email) "
        "VALUES "
        "(:id, :first, :last, :middle, :address, "
        "CAST(NULLIF(:birth, '') AS DATE), :email)"
        );

    if (!prepared) {
        qWarning() << query.lastError().text();
        db.rollback();
        return false;
    }

    bindContact(query, contact);

    if (!query.exec()) {
        qWarning() << "Contact insert error:"
                   << query.lastError().text();

        db.rollback();
        return false;
    }

    // Сохраняем все номера телефона
    if (!insertPhones(db, contact)) {
        db.rollback();
        return false;
    }

    if (!db.commit()) {
        qWarning() << db.lastError().text();
        db.rollback();
        return false;
    }

    return true;
}


// Изменение контакта
bool PostgresContactRepository::update(
    const Contact& contact)
{
    QSqlDatabase db =
        QSqlDatabase::database(connectionName, false);

    if (!db.isValid() || !db.isOpen()) {
        return false;
    }

    if (!db.transaction()) {
        qWarning() << db.lastError().text();
        return false;
    }

    QSqlQuery query(db);

    bool prepared = query.prepare(
        "UPDATE contacts SET "
        "first_name = :first, "
        "last_name = :last, "
        "middle_name = :middle, "
        "address = :address, "
        "birth_date = CAST(NULLIF(:birth, '') AS DATE), "
        "email = :email "
        "WHERE id = :id"
        );

    if (!prepared) {
        qWarning() << query.lastError().text();
        db.rollback();
        return false;
    }

    bindContact(query, contact);

    if (!query.exec() || query.numRowsAffected() != 1) {
        qWarning() << "Contact update error:"
                   << query.lastError().text();

        db.rollback();
        return false;
    }

    // Удаляем старые номера контакта
    QSqlQuery deletePhones(db);

    deletePhones.prepare(
        "DELETE FROM phone_numbers "
        "WHERE contact_id = :id"
        );

    deletePhones.bindValue(":id", contact.getId());

    if (!deletePhones.exec()) {
        qWarning() << deletePhones.lastError().text();
        db.rollback();
        return false;
    }

    // Сохраняем обновлённые номера
    if (!insertPhones(db, contact)) {
        db.rollback();
        return false;
    }

    if (!db.commit()) {
        qWarning() << db.lastError().text();
        db.rollback();
        return false;
    }

    return true;
}


// Удаление контакта
bool PostgresContactRepository::remove(int id)
{
    QSqlDatabase db =
        QSqlDatabase::database(connectionName, false);

    if (!db.isValid() || !db.isOpen()) {
        return false;
    }

    QSqlQuery query(db);

    if (!query.prepare(
            "DELETE FROM contacts WHERE id = :id"
            )) {
        qWarning() << query.lastError().text();
        return false;
    }

    query.bindValue(":id", id);

    if (!query.exec()) {
        qWarning() << query.lastError().text();
        return false;
    }

    // ON DELETE CASCADE удаляет номера автоматически
    return query.numRowsAffected() == 1;
}


// Получение всех контактов
std::vector<Contact>
PostgresContactRepository::findAll() const
{
    QSqlDatabase db =
        QSqlDatabase::database(connectionName, false);

    if (!db.isValid() || !db.isOpen()) {
        throw std::runtime_error(
            "PostgreSQL connection unavailable"
            );
    }

    std::vector<Contact> contacts;

    // Соответствие ID и позиции в массиве
    std::unordered_map<int, std::size_t> positions;

    QSqlQuery query(db);

    if (!query.exec(
            "SELECT id, first_name, last_name, "
            "middle_name, address, birth_date, email "
            "FROM contacts ORDER BY id"
            )) {
        qWarning() << query.lastError().text();

        throw std::runtime_error(
            "Cannot load PostgreSQL contacts"
            );
    }

    while (query.next()) {
        int id = query.value(0).toInt();

        Contact contact(
            id,
            toString(query.value(1)),
            toString(query.value(2)),
            toString(query.value(6))
            );

        contact.setMiddleName(
            toString(query.value(3))
            );

        contact.setAddress(
            toString(query.value(4))
            );

        // Преобразование даты в ДД.ММ.ГГГГ
        if (!query.value(5).isNull()) {
            QDate date = query.value(5).toDate();

            contact.setBirthDate(
                date.toString("dd.MM.yyyy")
                    .toStdString()
                );
        }

        positions[id] = contacts.size();
        contacts.push_back(contact);
    }

    query.finish();

    // Загрузка всех телефонных номеров
    QSqlQuery phoneQuery(db);

    if (!phoneQuery.exec(
            "SELECT contact_id, number, phone_type "
            "FROM phone_numbers "
            "ORDER BY contact_id, id"
            )) {
        qWarning() << phoneQuery.lastError().text();

        throw std::runtime_error(
            "Cannot load PostgreSQL phone numbers"
            );
    }

    while (phoneQuery.next()) {
        int contactId = phoneQuery.value(0).toInt();

        auto it = positions.find(contactId);

        if (it == positions.end()) {
            continue;
        }

        std::string number =
            toString(phoneQuery.value(1));

        PhoneType type = static_cast<PhoneType>(
            phoneQuery.value(2).toInt()
            );

        contacts[it->second].addPhoneNumber(
            PhoneNumber(number, type)
            );
    }

    return contacts;
}
