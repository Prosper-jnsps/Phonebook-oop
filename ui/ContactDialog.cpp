
#include "ContactDialog.h"
#include "ContactValidator.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QMessageBox>

// Конструктор окна добавления контакта
ContactDialog::ContactDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Добавление контакта");
    setMinimumSize(570, 650);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(25, 25, 25, 25);

    // Заголовок
    auto *title = new QLabel("Новый контакт");
    title->setObjectName("dialogTitle");
    mainLayout->addWidget(title);

    // Поля контакта
    firstNameEdit = new QLineEdit();
    lastNameEdit = new QLineEdit();
    middleNameEdit = new QLineEdit();
    addressEdit = new QLineEdit();
    birthDateEdit = new QLineEdit();
    emailEdit = new QLineEdit();

    // Автоматическое добавление точек в дату
    // Формат: ДД.ММ.ГГГГ
    birthDateEdit->setInputMask("00.00.0000;_");

    auto *form = new QFormLayout();
    form->setSpacing(12);

    form->addRow("Имя *:", firstNameEdit);
    form->addRow("Фамилия *:", lastNameEdit);
    form->addRow("Отчество:", middleNameEdit);
    form->addRow("Адрес:", addressEdit);
    form->addRow("Дата рождения:", birthDateEdit);
    form->addRow("Email *:", emailEdit);

    mainLayout->addLayout(form);

    // Заголовок телефонных номеров
    mainLayout->addWidget(
        new QLabel("Телефонные номера *")
        );

    // Таблица телефонных номеров
    phoneTable = new QTableWidget(0, 3, this);

    phoneTable->setHorizontalHeaderLabels({
        "Номер телефона",
        "Тип",
        ""
    });

    QHeaderView *header = phoneTable->horizontalHeader();

    // Не растягиваем последнюю колонку
    header->setStretchLastSection(false);

    // Первые две колонки занимают свободное место
    header->setSectionResizeMode(
        0, QHeaderView::Stretch
        );

    header->setSectionResizeMode(
        1, QHeaderView::Stretch
        );

    // Узкая колонка для крестика
    header->setSectionResizeMode(
        2, QHeaderView::Fixed
        );

    header->resizeSection(2, 38);

    phoneTable->verticalHeader()->setVisible(false);
    phoneTable->setMinimumHeight(150);

    mainLayout->addWidget(phoneTable);

    // Кнопка добавления номера
    auto *addPhoneButton =
        new QPushButton("+ Добавить номер");

    addPhoneButton->setMinimumHeight(40);

    mainLayout->addWidget(addPhoneButton);

    // Подключение кнопки добавления номера
    connect(
        addPhoneButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            addPhoneRow();
            phoneTable->scrollToBottom();
        }
        );

    // Один номер по умолчанию
    addPhoneRow();

    mainLayout->addStretch();

    // Кнопки сохранения и отмены
    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Save |
        QDialogButtonBox::Cancel
        );

    buttons->button(
               QDialogButtonBox::Save
               )->setText("Сохранить");

    buttons->button(
               QDialogButtonBox::Cancel
               )->setText("Отмена");

    mainLayout->addWidget(buttons);

    connect(
        buttons,
        &QDialogButtonBox::accepted,
        this,
        &ContactDialog::accept
        );

    connect(
        buttons,
        &QDialogButtonBox::rejected,
        this,
        &QDialog::reject
        );

    // Тёмная тема приложения
    setStyleSheet(R"(
        QDialog {
            background-color: #0c1429;
            color: #eef2ff;
            font-family: "Segoe UI";
            font-size: 13px;
        }

        QLabel {
            color: #dce5ff;
        }

        QLabel#dialogTitle {
            color: white;
            font-size: 23px;
            font-weight: bold;
        }

        QLineEdit, QComboBox {
            background-color: #17233c;
            color: white;
            border: 1px solid #465b86;
            border-radius: 7px;
            padding: 8px;
            min-height: 20px;
        }

        QTableWidget {
            background-color: #111b30;
            color: white;
            border: 1px solid #324365;
            selection-background-color: #5133b9;
        }

        QHeaderView::section {
            background-color: #223253;
            color: white;
            padding: 8px;
            border: none;
        }

        QPushButton {
            background-color: #2946a4;
            color: white;
            border: 1px solid #5274dd;
            border-radius: 8px;
            padding: 10px 15px;
        }

        QPushButton:hover {
            background-color: #513ac0;
        }
    )");
}


// Добавление строки телефонного номера
void ContactDialog::addPhoneRow()
{
    int row = phoneTable->rowCount();

    phoneTable->insertRow(row);

    // Поле номера телефона
    auto *numberEdit = new QLineEdit();
    numberEdit->setPlaceholderText("+2250102030405");

    // Выбор типа телефона
    auto *typeCombo = new QComboBox();

    typeCombo->addItem(
        "Домашний",
        static_cast<int>(PhoneType::Home)
        );

    typeCombo->addItem(
        "Рабочий",
        static_cast<int>(PhoneType::Work)
        );

    typeCombo->addItem(
        "Служебный",
        static_cast<int>(PhoneType::Service)
        );

    // Маленький крестик удаления
    auto *removeButton = new QPushButton("✕");

    removeButton->setToolTip("Удалить этот номер");
    removeButton->setFixedSize(24, 24);

    removeButton->setStyleSheet(R"(
        QPushButton {
            background: transparent;
            color: #ff667f;
            border: none;
            border-radius: 6px;
            font-size: 16px;
            font-weight: bold;
            padding: 0px;
        }

        QPushButton:hover {
            background-color: #49243b;
            color: #ff9aab;
        }
    )");

    // Добавление полей в таблицу
    phoneTable->setCellWidget(
        row, 0, numberEdit
        );

    phoneTable->setCellWidget(
        row, 1, typeCombo
        );

    // Контейнер для центрирования крестика
    auto *container = new QWidget();

    auto *layout = new QHBoxLayout(container);

    layout->setContentsMargins(0, 0, 0, 0);
    layout->setAlignment(Qt::AlignCenter);

    layout->addWidget(removeButton);

    phoneTable->setCellWidget(
        row, 2, container
        );

    phoneTable->setRowHeight(row, 44);

    // Удаление только выбранной строки
    connect(
        removeButton,
        &QPushButton::clicked,
        this,
        [this, container]()
        {
            for (int i = 0;
                 i < phoneTable->rowCount();
                 ++i)
            {
                if (phoneTable->cellWidget(i, 2)
                    == container)
                {
                    phoneTable->removeRow(i);
                    return;
                }
            }
        }
        );
}


// Создание объекта Contact
Contact ContactDialog::makeContact(int id) const
{
    auto getText = [](QLineEdit *edit)
    {
        return edit->text()
        .trimmed()
            .toUtf8()
            .toStdString();
    };

    Contact contact(
        id,
        getText(firstNameEdit),
        getText(lastNameEdit),
        getText(emailEdit)
        );

    contact.setMiddleName(
        getText(middleNameEdit)
        );

    contact.setAddress(
        getText(addressEdit)
        );

    // Обработка необязательной даты рождения
    QString birthDate =
        birthDateEdit->text().trimmed();

    QString dateDigits = birthDate;
    dateDigits.remove('.');

    // Если дата не введена, оставляем поле пустым
    if (dateDigits.isEmpty()) {
        birthDate.clear();
    }

    contact.setBirthDate(
        birthDate.toUtf8().toStdString()
        );

    // Получение всех телефонных номеров
    for (int row = 0;
         row < phoneTable->rowCount();
         ++row)
    {
        auto *numberEdit =
            qobject_cast<QLineEdit *>(
                phoneTable->cellWidget(row, 0)
                );

        auto *typeCombo =
            qobject_cast<QComboBox *>(
                phoneTable->cellWidget(row, 1)
                );

        if (!numberEdit || !typeCombo) {
            continue;
        }

        PhoneType type =
            static_cast<PhoneType>(
                typeCombo->currentData().toInt()
                );

        contact.addPhoneNumber(
            PhoneNumber(
                getText(numberEdit),
                type
                )
            );
    }

    return contact;
}


// Проверка данных перед сохранением
void ContactDialog::accept()
{
    Contact contact = makeContact(0);

    // Проверка обязательных полей
    if (!ContactValidator::validateName(
            contact.getFirstName()) ||
        !ContactValidator::validateName(
            contact.getLastName()) ||
        !ContactValidator::validateEmail(
            contact.getEmail()))
    {
        QMessageBox::warning(
            this,
            "Ошибка",
            "Проверьте имя, фамилию и email."
            );

        return;
    }

    // Проверка отчества
    if (!contact.getMiddleName().empty() &&
        !ContactValidator::validateName(
            contact.getMiddleName()))
    {
        QMessageBox::warning(
            this,
            "Ошибка",
            "Некорректное отчество."
            );

        return;
    }

    // Проверка даты рождения
    if (!contact.getBirthDate().empty() &&
        !ContactValidator::validateBirthDate(
            contact.getBirthDate()))
    {
        QMessageBox::warning(
            this,
            "Ошибка",
            "Некорректная дата рождения."
            );

        return;
    }

    // Проверка наличия телефонных номеров
    if (contact.getPhoneNumbers().empty()) {
        QMessageBox::warning(
            this,
            "Ошибка",
            "Добавьте хотя бы один номер телефона."
            );

        return;
    }

    // Проверка каждого номера телефона
    for (const PhoneNumber& phone :
         contact.getPhoneNumbers())
    {
        if (!ContactValidator::validatePhone(
                phone.getNumber()))
        {
            QMessageBox::warning(
                this,
                "Ошибка",
                "Некорректный номер телефона: " +
                    QString::fromStdString(
                        phone.getNumber()
                        )
                );

            return;
        }
    }

    // Все проверки пройдены
    QDialog::accept();
}


void ContactDialog::setContact(const Contact& contact)
{
    // Заголовок окна редактирования
    setWindowTitle("Изменение контакта");

    auto *title = findChild<QLabel*>("dialogTitle");

    if (title) {
        title->setText("Изменить контакт");
    }

    // Заполнение полей существующими данными
    firstNameEdit->setText(
        QString::fromStdString(contact.getFirstName())
        );

    lastNameEdit->setText(
        QString::fromStdString(contact.getLastName())
        );

    middleNameEdit->setText(
        QString::fromStdString(contact.getMiddleName())
        );

    addressEdit->setText(
        QString::fromStdString(contact.getAddress())
        );

    birthDateEdit->setText(
        QString::fromStdString(contact.getBirthDate())
        );

    emailEdit->setText(
        QString::fromStdString(contact.getEmail())
        );

    // Очистка стандартных строк телефонов
    phoneTable->setRowCount(0);

    // Загрузка существующих телефонных номеров
    for (const PhoneNumber& phone :
         contact.getPhoneNumbers())
    {
        addPhoneRow();

        int row = phoneTable->rowCount() - 1;

        auto *numberEdit = qobject_cast<QLineEdit*>(
            phoneTable->cellWidget(row, 0)
            );

        auto *typeCombo = qobject_cast<QComboBox*>(
            phoneTable->cellWidget(row, 1)
            );

        if (numberEdit) {
            numberEdit->setText(
                QString::fromStdString(phone.getNumber())
                );
        }

        if (typeCombo) {
            int index = typeCombo->findData(
                static_cast<int>(phone.getType())
                );

            if (index >= 0) {
                typeCombo->setCurrentIndex(index);
            }
        }
    }
}
