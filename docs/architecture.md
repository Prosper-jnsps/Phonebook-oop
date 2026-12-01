# Курсовая работа по ООП — телефонный справочник

## Задача 0. Проектирование архитектуры приложения

**Цель:** разработать архитектуру телефонного справочника на C++, позволяющую сначала реализовать консольную версию с хранением контактов в файле, а затем добавить графический интерфейс Qt и альтернативное хранилище PostgreSQL без переписывания основной логики.

## 1. Основные сущности

### `PhoneNumber`
Структура для хранения одного телефонного номера:
- `number` — строка номера;
- `type` — тип номера: домашний (`Home`), рабочий (`Work`) или служебный (`Service`).

### `Contact`
Класс, представляющий контакт. Предполагаемые поля:
- `id` — уникальный идентификатор контакта;
- `firstName` — имя (обязательно);
- `lastName` — фамилия (обязательно);
- `middleName` — отчество;
- `address` — адрес;
- `birthDate` — дата рождения;
- `email` — электронная почта (обязательно);
- `phoneNumbers` — коллекция номеров типа `PhoneNumber` (не менее одного номера при создании).

Один контакт может содержать произвольное количество телефонных номеров.

## 2. Классы и их назначение

| Класс | Назначение |
| --- | --- |
| `Contact` | Хранение данных одного контакта. |
| `PhoneNumber` | Хранение номера телефона и его категории. |
| `ContactValidator` | Проверка корректности входных данных и удаление незначащих пробелов. |
| `ContactService` | Добавление, изменение, удаление, поиск и сортировка контактов; координация проверки и хранения. |
| `IContactRepository` | Абстрактный интерфейс для доступа к хранилищу контактов. |
| `FileContactRepository` | Реализация хранения и чтения контактов из файла. |
| `PostgresContactRepository` | Реализация хранения контактов в PostgreSQL. |
| `ConsoleUI` | Взаимодействие с пользователем через консоль (задача 1). |
| `MainWindow` и `ContactDialog` | Главное окно и форма редактирования контакта в Qt (задача 2). |

## 3. Взаимодействие классов

```mermaid
classDiagram
    class Contact {
        id
        firstName
        lastName
        middleName
        address
        birthDate
        email
        phoneNumbers
    }
    class PhoneNumber {
        number
        type
    }
    class ContactValidator {
        validateContact(contact)
        validateName(value)
        validatePhone(value)
        validateEmail(value)
        validateBirthDate(value)
    }
    class ContactService {
        addContact(contact)
        updateContact(contact)
        removeContact(id)
        searchContacts(criteria)
        sortContacts(field)
    }
    class IContactRepository {
        <<interface>>
        add(contact)
        update(contact)
        remove(id)
        findAll()
    }
    class FileContactRepository
    class PostgresContactRepository
    class ConsoleUI
    class MainWindow

    Contact "1" *-- "1..*" PhoneNumber : номера
    ContactService --> ContactValidator : проверка
    ContactService --> IContactRepository : хранение
    FileContactRepository ..|> IContactRepository
    PostgresContactRepository ..|> IContactRepository
    ConsoleUI --> ContactService
    MainWindow --> ContactService
```

**Примечание:** наличие одного или нескольких номеров контролируется при создании контакта; хранимые данные могут проверяться повторно при чтении.

## 4. Требования к проверке данных

- **Имя, фамилия, отчество:** допускаются буквы, цифры, дефис и пробел; первый символ — буква; дефис не допускается в начале и в конце. Краевые незначащие пробелы удаляются.
- **Телефон:** необходимо принимать форматы из задания: `+78121234567`, `88121234567`, `+7(812)1234567`, `8(812)1234567`, `+7(812)123-45-67`, `8(812)123-45-67`.
- **Дата рождения:** должна быть строго раньше текущей даты; нужно учитывать число дней в месяце и високосные годы.
- **Email:** нужно проверить структуру адреса и допустимые символы согласно заданию, удалить незначащие пробелы, включая пробелы около `@`.

Для проверки формата строк предполагается использовать регулярные выражения. Проверка календарной даты выполняется дополнительно, поскольку одно только регулярное выражение не гарантирует существование даты. Реализация проверки кириллических символов в консольной версии требует отдельного внимания.

## 5. Этапы реализации

### Задача 0 — архитектура
Подготовить описание классов, их назначения и взаимодействия. Реализация программы на этом этапе не требуется.

### Задача 1 — консольное приложение без Qt
Реализовать `Contact`, `PhoneNumber`, `ContactValidator`, `ContactService`, `IContactRepository`, `FileContactRepository`, `ConsoleUI`. Обеспечить создание, изменение, удаление, поиск, сортировку, загрузку и сохранение контактов в файле.

### Задача 2 — графический интерфейс и PostgreSQL
Добавить `MainWindow`, `ContactDialog` и `PostgresContactRepository`. Сохранить файловое хранилище. Выбор реализации `IContactRepository` сделать в `main` либо через файл конфигурации (как разрешено в задании).

## 6. Предлагаемая организация файлов

```text
Phonebook-oop/
├── CMakeLists.txt
├── README.md
├── docs/
│   └── architecture.md
├── include/
│   ├── Contact.h
│   ├── PhoneNumber.h
│   ├── ContactValidator.h
│   ├── ContactService.h
│   └── IContactRepository.h
├── src/
│   ├── Contact.cpp
│   ├── ContactValidator.cpp
│   └── ContactService.cpp
├── storage/
│   ├── FileContactRepository.h
│   ├── FileContactRepository.cpp
│   ├── PostgresContactRepository.h
│   └── PostgresContactRepository.cpp
└── ui/
    ├── ConsoleUI.cpp
    ├── MainWindow.h
    ├── MainWindow.cpp
    ├── ContactDialog.h
    └── ContactDialog.cpp
```

Дерево описывает **планируемую** структуру, а не файлы, которые необходимо создавать в задаче 0. На данном этапе достаточно `docs/architecture.md` (и уже существующего `README.md`).

## 7. Используемые принципы ООП

- **Инкапсуляция:** данные контакта обрабатываются через методы классов.
- **Абстракция:** `IContactRepository` задаёт общий контракт хранилища.
- **Полиморфизм:** `ContactService` работает с файловой или PostgreSQL-реализацией через общий интерфейс.
- **Разделение ответственности:** интерфейс, бизнес-логика, проверка данных и хранение не смешиваются в одном классе.

## 8. Организация работы в Git

Для этой задачи использовать отдельную ветку `task-0-architecture` и открыть Pull Request в `main`. Pull Request не закрывать до принятия задания преподавателем. Для следующих задач также создавать отдельные ветки и Pull Requests.
