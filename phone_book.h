#ifndef PHONE_BOOK_H
#define PHONE_BOOK_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QFormLayout>
#include <QGroupBox>
#include <QMap>
#include <QDateEdit>
#include <QTableWidget>
#include <QLabel>
#include <QComboBox>
#include <QMessageBox>
#include <QRegularExpression>
#include <QFile>
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QStackedWidget>
#include <QFrame>
#include <QHeaderView>

class Contact {
public:
    QString firstName;
    QString lastName;
    QString middleName;
    QString address;
    QDate birthday;
    QString email;
    QStringList phones;

    QString fullName() const {
        return lastName + " " + firstName + " " + middleName;
    }

    QString getPhonesString() const {
        return phones.join("; ");
    }
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void showAddForm();
    void showEditForm();
    void cancelForm();
    void saveContact();
    void deleteContact();
    void searchContact();
    void clearSearch();

    void onContactSelected();

    void autoCompleteEmail();
    void addPhoneLine();
    void removePhoneLine();

    void saveToFile();
    void loadFromFile();

    // Валидация
    bool validateNameField(const QString &text, const QString &fieldName);
    bool validateAllFields();
    bool validateEmailField(const QString &email);
    bool validatePhoneField(const QString &phone);

private:
    // Основные виджеты
    QStackedWidget *mainStack;
    QWidget *tablePage;
    QWidget *formPage;

    // Виджеты табличной страницы
    QTableWidget *contactsTable;
    QLineEdit *searchEdit;
    QComboBox *searchFieldsCombo;
    QPushButton *addButton;
    QPushButton *editButton;
    QPushButton *deleteButton;

    // Виджеты формы ввода
    QLineEdit *firstNameEdit;
    QLineEdit *lastNameEdit;
    QLineEdit *middleNameEdit;
    QComboBox *addressCombo;
    QDateEdit *birthdayEdit;
    QLineEdit *emailEdit;

    QVBoxLayout *phonesLayout;
    QList<QWidget*> phoneLineWidgets;

    QPushButton *saveFormButton;
    QPushButton *cancelFormButton;

    // Данные
    QList<Contact> contacts;
    int currentEditIndex;

    // Методы
    void setupUI();
    void setupTablePage();
    void setupFormPage();
    void updateContactTable();
    void clearForm();
    void loadContactIntoForm(int index);

    void saveContacts(const QString &filename);
    void loadContacts(const QString &filename);

    bool searchInAllFields(const Contact &contact, const QString &searchText);
    bool searchInPhones(const Contact &contact, const QString &searchText);
};

#endif // PHONE_BOOK_H
