
#pragma once

#include <QDialog>
#include "Contact.h"

class QLineEdit;
class QTableWidget;

class ContactDialog : public QDialog
{
public:
    explicit ContactDialog(QWidget *parent = nullptr);

    Contact makeContact(int id) const;

    void setContact(const Contact& contact);
protected:
    void accept() override;

private:
    QLineEdit *firstNameEdit;
    QLineEdit *lastNameEdit;
    QLineEdit *middleNameEdit;
    QLineEdit *addressEdit;
    QLineEdit *birthDateEdit;
    QLineEdit *emailEdit;

    QTableWidget *phoneTable;

    void addPhoneRow();
};
