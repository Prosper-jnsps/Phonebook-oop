
#include <QApplication>
#include <QDebug>
#include <QDir>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>

#include <exception>
#include <memory>

#include "MainWindow.h"
#include "ContactService.h"
#include "IContactRepository.h"
#include "FileContactRepository.h"
#include "PostgresContactRepository.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // true  - PostgreSQL
    // false - Файловое хранилище
    const bool usePostgreSQL = false;

    std::unique_ptr<IContactRepository> repository;
    QSqlDatabase db;

    try {
        if (usePostgreSQL) {
            const QString connectionName =
                "phonebook_postgres";

            bool confirmed = false;

            QString password = QInputDialog::getText(
                nullptr,
                "Подключение к PostgreSQL",
                "Пароль пользователя postgres:",
                QLineEdit::Password,
                QString(),
                &confirmed
                );

            if (!confirmed) {
                return 0;
            }

            db = QSqlDatabase::addDatabase(
                "QPSQL", connectionName
                );

            db.setHostName("127.0.0.1");
            db.setPort(5432);
            db.setDatabaseName("phonebook_db");

            if (!db.open("postgres", password)) {
                QMessageBox::critical(
                    nullptr,
                    "Ошибка PostgreSQL",
                    "Не удалось подключиться к базе данных:\n"
                        + db.lastError().text()
                    );
                return 1;
            }

            password.clear();

            qDebug() << "PostgreSQL: connexion reussie!";

            repository =
                std::make_unique<PostgresContactRepository>(
                    connectionName
                    );
        }
        else {
            repository =
                std::make_unique<FileContactRepository>(
                    "contacts.txt"
                    );

            qDebug()
                << "Файловое хранилище:"
                << QDir::current().absoluteFilePath(
                       "contacts.txt"
                       );
        }

        ContactService service(*repository);

        MainWindow window(service);
        window.show();

        return app.exec();
    }
    catch (const std::exception& e) {
        QMessageBox::critical(
            nullptr,
            "Ошибка приложения",
            QString::fromUtf8(e.what())
            );
        return 1;
    }
}
