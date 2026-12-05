
#pragma once

#include <QMainWindow>
#include "ContactService.h"

class QTableWidget;
class QLineEdit;
class QPushButton;
class QLabel;

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(
        ContactService& service,
        QWidget* parent = nullptr
        );

private:
    ContactService& service;

    QTableWidget* table;
    QLineEdit* searchEdit;

    QPushButton* addButton;
    QPushButton* editButton;
    QPushButton* deleteButton;

    QLabel* counter;

    void setupInterface();
    void loadContacts();
};
