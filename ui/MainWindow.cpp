
#include "MainWindow.h"
#include "ContactDialog.h"

#include <QApplication>
#include <QAbstractItemView>
#include <QFrame>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QLineEdit>
#include <QLinearGradient>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPushButton>
#include <QStyledItemDelegate>
#include <QStyle>
#include <QStyleOptionViewItem>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>
#include <QStringList>

#include <exception>


// Фон приложения с синими волнами
class WaveBackground : public QWidget
{
public:
    explicit WaveBackground(QWidget* parent = nullptr)
        : QWidget(parent)
    {
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);

        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);

        const qreal w = width();
        const qreal h = height();

        QLinearGradient base(0, 0, w, h);

        base.setColorAt(0, QColor("#0a1a34"));
        base.setColorAt(0.55, QColor("#071429"));
        base.setColorAt(1, QColor("#091a35"));

        p.fillRect(rect(), base);

        // Верхняя декоративная волна
        QPainterPath topWave;

        topWave.moveTo(w * 0.69, 0);

        topWave.cubicTo(
            w * 0.82, h * 0.13,
            w * 0.94, h * 0.06,
            w, 0
            );

        topWave.lineTo(w, h * 0.18);

        topWave.cubicTo(
            w * 0.92, h * 0.11,
            w * 0.79, h * 0.20,
            w * 0.68, h * 0.19
            );

        topWave.closeSubpath();

        QLinearGradient topColor(
            w * 0.70, 0,
            w, h * 0.18
            );

        topColor.setColorAt(0, QColor("#102954"));
        topColor.setColorAt(1, QColor("#10439a"));

        p.fillPath(topWave, topColor);

        // Нижняя декоративная волна
        QPainterPath bottomWave;

        bottomWave.moveTo(0, h);
        bottomWave.lineTo(w, h);
        bottomWave.lineTo(w, h * 0.83);

        bottomWave.cubicTo(
            w * 0.76, h * 1.02,
            w * 0.46, h * 0.88,
            0, h * 0.98
            );

        bottomWave.closeSubpath();

        QLinearGradient bottomColor(
            w, h * 0.82,
            w * 0.33, h
            );

        bottomColor.setColorAt(0, QColor("#0c377d"));
        bottomColor.setColorAt(1, QColor("#091d40"));

        p.fillPath(bottomWave, bottomColor);
    }
};


// Убираем рамку фокуса вокруг отдельной ячейки
class NoFocusItemDelegate : public QStyledItemDelegate
{
public:
    explicit NoFocusItemDelegate(QObject* parent = nullptr)
        : QStyledItemDelegate(parent)
    {
    }

    void paint(
        QPainter* painter,
        const QStyleOptionViewItem& option,
        const QModelIndex& index
        ) const override
    {
        QStyleOptionViewItem opt(option);

        opt.state &= ~QStyle::State_HasFocus;

        QStyledItemDelegate::paint(
            painter,
            opt,
            index
            );
    }
};


// Правильная нумерация после сортировки
class VisibleRowNumberDelegate : public QStyledItemDelegate
{
public:
    explicit VisibleRowNumberDelegate(QObject* parent = nullptr)
        : QStyledItemDelegate(parent)
    {
    }

    void paint(
        QPainter* painter,
        const QStyleOptionViewItem& option,
        const QModelIndex& index
        ) const override
    {
        QStyleOptionViewItem opt(option);

        initStyleOption(&opt, index);

        opt.state &= ~QStyle::State_HasFocus;

        opt.text = QString::number(index.row() + 1);

        const QWidget* widget = opt.widget;

        QStyle* style = widget
                            ? widget->style()
                            : QApplication::style();

        style->drawControl(
            QStyle::CE_ItemViewItem,
            &opt,
            painter,
            widget
            );
    }
};


// Конструктор главного окна
MainWindow::MainWindow(
    ContactService& service,
    QWidget* parent
    )
    : QMainWindow(parent),
    service(service)
{
    setupInterface();
    loadContacts();
}


// Создание интерфейса
void MainWindow::setupInterface()
{
    setWindowTitle("Телефонный справочник");

    resize(1280, 760);

    QWidget* central = new QWidget(this);
    central->setObjectName("central");

    setCentralWidget(central);

    auto* rootLayout = new QHBoxLayout(central);

    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);


    // ==============================
    // БОКОВАЯ ПАНЕЛЬ
    // ==============================

    QFrame* sidebar = new QFrame(central);

    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(260);

    auto* sideLayout = new QVBoxLayout(sidebar);

    sideLayout->setContentsMargins(20, 42, 20, 25);
    sideLayout->setSpacing(20);

    QLabel* logo = new QLabel(
        "◆  PHONEBOOK",
        sidebar
        );

    logo->setObjectName("logo");

    sideLayout->addWidget(logo);
    sideLayout->addSpacing(55);

    // Единственная страница приложения
    QPushButton* contactsNav =
        new QPushButton("◉   Контакты", sidebar);

    contactsNav->setObjectName("contactsNav");
    contactsNav->setMinimumHeight(64);

    sideLayout->addWidget(contactsNav);

    // Ненужные кнопки меню удалены
    sideLayout->addStretch();

    rootLayout->addWidget(sidebar);


    // ==============================
    // ОСНОВНАЯ ОБЛАСТЬ
    // ==============================

    WaveBackground* content =
        new WaveBackground(central);

    auto* mainLayout = new QVBoxLayout(content);

    mainLayout->setContentsMargins(42, 35, 38, 38);
    mainLayout->setSpacing(20);


    // Заголовок
    QLabel* heading = new QLabel(
        "Список контактов",
        content
        );

    heading->setObjectName("heading");

    QLabel* subtitle = new QLabel(
        "Управление контактами, поиск и редактирование",
        content
        );

    subtitle->setObjectName("subtitle");

    mainLayout->addWidget(heading);
    mainLayout->addWidget(subtitle);
    mainLayout->addSpacing(8);


    // ==============================
    // ПОИСК
    // ==============================

    searchEdit = new QLineEdit(content);

    searchEdit->setObjectName("searchEdit");

    searchEdit->setPlaceholderText(
        "Поиск контакта..."
        );

    searchEdit->setMinimumHeight(58);

    // Значок поиска справа
    QPixmap searchPixmap(26, 26);

    searchPixmap.fill(Qt::transparent);

    {
        QPainter iconPainter(&searchPixmap);

        iconPainter.setRenderHint(
            QPainter::Antialiasing
            );

        iconPainter.setPen(
            QPen(QColor("#b9d1ff"), 2.2)
            );

        iconPainter.setBrush(Qt::NoBrush);

        iconPainter.drawEllipse(
            QRectF(3, 3, 14, 14)
            );

        iconPainter.drawLine(
            QPointF(16, 16),
            QPointF(23, 23)
            );
    }

    searchEdit->addAction(
        QIcon(searchPixmap),
        QLineEdit::TrailingPosition
        );

    mainLayout->addWidget(searchEdit);
    mainLayout->addSpacing(6);


    // ==============================
    // ТАБЛИЦА КОНТАКТОВ
    // ==============================

    table = new QTableWidget(0, 6, content);

    table->setObjectName("contactsTable");

    table->setHorizontalHeaderLabels({
        "№",
        "Имя",
        "Фамилия",
        "Отчество",
        "Email",
        "Телефон"
    });

    table->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    table->horizontalHeader()->setMinimumHeight(54);

    table->verticalHeader()->setVisible(false);

    table->verticalHeader()->setDefaultSectionSize(56);

    table->setShowGrid(false);

    table->setAlternatingRowColors(true);

    table->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );

    table->setSelectionMode(
        QAbstractItemView::SingleSelection
        );

    table->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    table->setSortingEnabled(true);

    // Выделение всей строки без рамки
    table->setItemDelegate(
        new NoFocusItemDelegate(table)
        );

    // Нумерация 1, 2, 3... после сортировки
    table->setItemDelegateForColumn(
        0,
        new VisibleRowNumberDelegate(table)
        );

    mainLayout->addWidget(table, 1);


    // ==============================
    // КНОПКИ УПРАВЛЕНИЯ
    // ==============================

    auto* actionsLayout = new QHBoxLayout();

    actionsLayout->setSpacing(12);

    addButton = new QPushButton(
        "＋  Добавить",
        content
        );

    editButton = new QPushButton(
        "✎  Изменить",
        content
        );

    deleteButton = new QPushButton(
        "▤  Удалить",
        content
        );

    // Все кнопки получают один стиль
    for (QPushButton* button :
         {addButton, editButton, deleteButton})
    {
        button->setObjectName("actionButton");

        button->setMinimumHeight(58);
        button->setMinimumWidth(146);
    }

    actionsLayout->addWidget(addButton);
    actionsLayout->addWidget(editButton);
    actionsLayout->addWidget(deleteButton);

    actionsLayout->addStretch();


    // Счётчик контактов справа
    counter = new QLabel(
        "Всего контактов: 0",
        content
        );

    counter->setObjectName("counter");

    actionsLayout->addWidget(counter);

    mainLayout->addLayout(actionsLayout);

    rootLayout->addWidget(content, 1);


    // ==============================
    // ОФОРМЛЕНИЕ ПРИЛОЖЕНИЯ
    // ==============================

    setStyleSheet(R"(

        QWidget#central {
            background-color: #09172d;
            color: #ecf2ff;
            font-family: "Segoe UI";
            font-size: 14px;
        }

        QFrame#sidebar {
            background-color: #0c1a33;
            border-right: 1px solid #2d4366;
        }

        QLabel#logo {
            background: transparent;
            color: #65b2ff;
            font-size: 23px;
            font-weight: bold;
        }

        /* Единственная активная страница */

        QPushButton#contactsNav {
            background-color: #0758df;
            border: 1px solid #3095ff;
            border-radius: 18px;
            color: white;
            font-size: 17px;
            font-weight: bold;
            text-align: left;
            padding-left: 24px;
        }

        QPushButton#contactsNav:hover {
            background-color: #116bf4;
        }


        /* Заголовки */

        QLabel#heading {
            background: transparent;
            color: white;
            font-size: 31px;
            font-weight: bold;
        }

        QLabel#subtitle {
            background: transparent;
            color: #b0c1e1;
            font-size: 16px;
        }


        /* Поле поиска */

        QLineEdit#searchEdit {
            background-color: #132340;
            color: #edf4ff;
            border: 1px solid #344d73;
            border-radius: 16px;
            padding: 12px 24px;
            font-size: 16px;
        }

        QLineEdit#searchEdit:focus {
            border: 1px solid #348cff;
        }


        /* Таблица контактов */

        QTableWidget#contactsTable {
            background-color: #0c1a32;
            alternate-background-color: #152640;
            color: #f0f4ff;
            border: 1px solid #344d72;
            border-radius: 16px;
            selection-background-color: #0959dc;
            selection-color: white;
            font-size: 15px;
        }

        QTableWidget#contactsTable::item {
            border: none;
            border-radius: 0px;
            margin: 0px;
            padding-left: 7px;
        }

        QTableWidget#contactsTable::item:selected {
            background-color: #0757d7;
            color: white;
            border: none;
            border-radius: 0px;
        }

        QHeaderView::section {
            background-color: #203351;
            color: white;
            border: none;
            padding: 9px;
            font-size: 15px;
            font-weight: bold;
        }


        /* ====================================
           КНОПКИ ДОБАВИТЬ, ИЗМЕНИТЬ, УДАЛИТЬ
           ОДИН ЦВЕТ В ОБЫЧНОМ СОСТОЯНИИ
           ==================================== */

        QPushButton#actionButton {
            background-color: #203251;
            color: #f0f3ff;
            border: 1px solid #4b648c;
            border-radius: 16px;
            font-size: 16px;
            font-weight: normal;
            padding: 8px 18px;
        }

        /* Цвет при наведении мыши */

        QPushButton#actionButton:hover {
            background-color: #30476d;
        }

        /* Синий цвет только при нажатии */

        QPushButton#actionButton:pressed {
            background-color: #0965e6;
            color: white;
            border: 1px solid #399dff;
        }


        /* Счётчик контактов */

        QLabel#counter {
            background: transparent;
            color: #d3def6;
            font-size: 15px;
        }

    )");


    // ==============================
    // ПОИСК КОНТАКТОВ
    // ==============================

    connect(
        searchEdit,
        &QLineEdit::textChanged,
        this,
        [this](const QString& query)
        {
            int visibleCount = 0;

            for (int row = 0;
                 row < table->rowCount();
                 ++row)
            {
                bool found = query.trimmed().isEmpty();

                for (int col = 1;
                     col < table->columnCount();
                     ++col)
                {
                    QTableWidgetItem* item =
                        table->item(row, col);

                    if (item &&
                        item->text().contains(
                            query,
                            Qt::CaseInsensitive
                            ))
                    {
                        found = true;
                        break;
                    }
                }

                table->setRowHidden(row, !found);

                if (found) {
                    ++visibleCount;
                }
            }

            counter->setText(
                QString("Найдено: %1 | Всего контактов: %2")
                    .arg(visibleCount)
                    .arg(table->rowCount())
                );
        }
        );


    // ==============================
    // ДОБАВЛЕНИЕ КОНТАКТА
    // ==============================

    connect(
        addButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            ContactDialog dialog(this);

            if (dialog.exec() != QDialog::Accepted) {
                return;
            }

            try {
                int newId = 1;

                for (const Contact& contact :
                     service.getAllContacts())
                {
                    if (contact.getId() >= newId) {
                        newId = contact.getId() + 1;
                    }
                }

                Contact contact =
                    dialog.makeContact(newId);

                if (service.addContact(contact)) {

                    loadContacts();
                    searchEdit->clear();

                    QMessageBox::information(
                        this,
                        "Успешно",
                        "Контакт успешно добавлен!"
                        );
                }
                else {
                    QMessageBox::warning(
                        this,
                        "Ошибка",
                        "Не удалось сохранить контакт."
                        );
                }
            }
            catch (const std::exception& e) {
                QMessageBox::critical(
                    this,
                    "Ошибка хранения данных",
                    QString::fromUtf8(e.what())
                    );
            }
        }
        );


    // ==============================
    // ИЗМЕНЕНИЕ КОНТАКТА
    // ==============================

    connect(
        editButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            int row = table->currentRow();

            if (row < 0) {
                QMessageBox::information(
                    this,
                    "Внимание",
                    "Сначала выберите контакт."
                    );

                return;
            }

            QTableWidgetItem* numberItem =
                table->item(row, 0);

            if (!numberItem) {
                return;
            }

            int contactId =
                numberItem->data(Qt::UserRole).toInt();

            try {
                auto contacts =
                    service.getAllContacts();

                for (const Contact& contact : contacts) {

                    if (contact.getId() != contactId) {
                        continue;
                    }

                    ContactDialog dialog(this);

                    dialog.setContact(contact);

                    if (dialog.exec() != QDialog::Accepted) {
                        return;
                    }

                    Contact updated =
                        dialog.makeContact(contactId);

                    if (service.updateContact(updated)) {

                        loadContacts();
                        searchEdit->clear();

                        QMessageBox::information(
                            this,
                            "Успешно",
                            "Контакт успешно изменён!"
                            );
                    }
                    else {
                        QMessageBox::warning(
                            this,
                            "Ошибка",
                            "Не удалось изменить контакт."
                            );
                    }

                    return;
                }

                QMessageBox::warning(
                    this,
                    "Ошибка",
                    "Контакт не найден."
                    );
            }
            catch (const std::exception& e) {
                QMessageBox::critical(
                    this,
                    "Ошибка хранения данных",
                    QString::fromUtf8(e.what())
                    );
            }
        }
        );


    // ==============================
    // УДАЛЕНИЕ КОНТАКТА
    // ==============================

    connect(
        deleteButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            int row = table->currentRow();

            if (row < 0) {
                QMessageBox::information(
                    this,
                    "Внимание",
                    "Сначала выберите контакт."
                    );

                return;
            }

            QTableWidgetItem* numberItem =
                table->item(row, 0);

            if (!numberItem) {
                return;
            }

            int contactId =
                numberItem->data(Qt::UserRole).toInt();

            try {
                auto contacts =
                    service.getAllContacts();

                for (const Contact& contact : contacts) {

                    if (contact.getId() != contactId) {
                        continue;
                    }

                    QString fullName =
                        QString::fromStdString(
                            contact.getFirstName() + " " +
                            contact.getLastName()
                            );

                    QMessageBox::StandardButton answer =
                        QMessageBox::question(
                            this,
                            "Подтверждение удаления",
                            "Вы действительно хотите удалить контакт:\n"
                                + fullName + "?",
                            QMessageBox::Yes | QMessageBox::No,
                            QMessageBox::No
                            );

                    if (answer != QMessageBox::Yes) {
                        return;
                    }

                    if (service.removeContact(contactId)) {

                        searchEdit->clear();
                        loadContacts();

                        QMessageBox::information(
                            this,
                            "Успешно",
                            "Контакт успешно удалён!"
                            );
                    }
                    else {
                        QMessageBox::warning(
                            this,
                            "Ошибка",
                            "Не удалось удалить контакт."
                            );
                    }

                    return;
                }

                QMessageBox::warning(
                    this,
                    "Ошибка",
                    "Контакт не найден."
                    );
            }
            catch (const std::exception& e) {
                QMessageBox::critical(
                    this,
                    "Ошибка хранения данных",
                    QString::fromUtf8(e.what())
                    );
            }
        }
        );
}


// ==============================
// ЗАГРУЗКА КОНТАКТОВ
// ==============================

void MainWindow::loadContacts()
{
    auto contacts = service.getAllContacts();

    table->setSortingEnabled(false);

    table->setRowCount(
        static_cast<int>(contacts.size())
        );

    for (int row = 0;
         row < static_cast<int>(contacts.size());
         ++row)
    {
        const Contact& contact = contacts[row];

        QStringList phones;

        for (const PhoneNumber& phone :
             contact.getPhoneNumbers())
        {
            phones << QString::fromStdString(
                phone.getNumber()
                );
        }

        QTableWidgetItem* numberItem =
            new QTableWidgetItem();

        numberItem->setData(Qt::EditRole, row + 1);

        numberItem->setData(
            Qt::UserRole,
            contact.getId()
            );

        table->setItem(row, 0, numberItem);


        // Имя
        table->setItem(
            row,
            1,
            new QTableWidgetItem(
                QString::fromStdString(
                    contact.getFirstName()
                    )
                )
            );


        // Фамилия
        table->setItem(
            row,
            2,
            new QTableWidgetItem(
                QString::fromStdString(
                    contact.getLastName()
                    )
                )
            );


        // Отчество
        table->setItem(
            row,
            3,
            new QTableWidgetItem(
                QString::fromStdString(
                    contact.getMiddleName()
                    )
                )
            );


        // Email
        table->setItem(
            row,
            4,
            new QTableWidgetItem(
                QString::fromStdString(
                    contact.getEmail()
                    )
                )
            );


        // Телефон
        table->setItem(
            row,
            5,
            new QTableWidgetItem(
                phones.join(", ")
                )
            );
    }

    counter->setText(
        QString("Всего контактов: %1")
            .arg(contacts.size())
        );

    table->setSortingEnabled(true);

    table->sortItems(
        0,
        Qt::AscendingOrder
        );
}
