#include "phone_book.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QFormLayout>
#include <QStackedWidget>
#include <QScrollArea>
#include <QFrame>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , mainStack(nullptr)
    , tablePage(nullptr)
    , formPage(nullptr)
    , contactsTable(nullptr)
    , searchEdit(nullptr)
    , searchFieldsCombo(nullptr)
    , firstNameEdit(nullptr)
    , lastNameEdit(nullptr)
    , middleNameEdit(nullptr)
    , birthdayEdit(nullptr)
    , emailEdit(nullptr)
    , currentEditIndex(-1)
{
    setupUI();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    // Создаем StackedWidget для переключения между страницами
    mainStack = new QStackedWidget(this);
    setCentralWidget(mainStack);

    setupTablePage();
    setupFormPage();

    // Добавляем страницы в стек
    mainStack->addWidget(tablePage);
    mainStack->addWidget(formPage);

    // Показываем страницу со списком
    mainStack->setCurrentWidget(tablePage);

    setWindowTitle("Телефонный справочник");
    resize(900, 600);
}

void MainWindow::setupTablePage() {
    tablePage = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(tablePage);

    // Панель поиска
    QGroupBox *searchGroup = new QGroupBox("", tablePage);
    QGridLayout *searchLayout = new QGridLayout(searchGroup);

    QLabel *searchFieldLabel = new QLabel("Искать по:", searchGroup);
    searchFieldsCombo = new QComboBox(searchGroup);
    searchFieldsCombo->addItem("Все поля");
    searchFieldsCombo->addItem("Фамилия");
    searchFieldsCombo->addItem("Имя");
    searchFieldsCombo->addItem("Отчество");
    searchFieldsCombo->addItem("Адрес");
    searchFieldsCombo->addItem("Email");
    searchFieldsCombo->addItem("Телефон");
    searchFieldsCombo->addItem("Дата рождения");

    QLabel *searchInputLabel = new QLabel("Запрос:", searchGroup);
    searchEdit = new QLineEdit(searchGroup);
    searchEdit->setPlaceholderText("Введите текст для поиска...");

    QPushButton *clearSearchBtn = new QPushButton("Очистить", searchGroup);

    searchLayout->addWidget(searchFieldLabel, 0, 0);
    searchLayout->addWidget(searchFieldsCombo, 0, 1);
    searchLayout->addWidget(searchInputLabel, 1, 0);
    searchLayout->addWidget(searchEdit, 1, 1);
    searchLayout->addWidget(clearSearchBtn, 1, 2);

    mainLayout->addWidget(searchGroup);

    contactsTable = new QTableWidget(tablePage);
    contactsTable->setColumnCount(7);
    QStringList headers;
    headers << "Фамилия" << "Имя" << "Отчество" << "Адрес" << "Дата рождения" << "Email" << "Телефоны";
    contactsTable->setHorizontalHeaderLabels(headers);
    contactsTable->setSortingEnabled(true);

    // Настройки отображения
    contactsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    contactsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    contactsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Автоматическое растяжение последней колонки
    contactsTable->horizontalHeader()->setStretchLastSection(true);

    // Устанавливаем ширины колонок
    contactsTable->setColumnWidth(0, 120); // Фамилия
    contactsTable->setColumnWidth(1, 100); // Имя
    contactsTable->setColumnWidth(2, 120); // Отчество
    contactsTable->setColumnWidth(3, 150); // Адрес
    contactsTable->setColumnWidth(4, 110); // Дата рождения
    contactsTable->setColumnWidth(5, 180); // Email

    mainLayout->addWidget(contactsTable, 1);

    // Панель кнопок
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    addButton = new QPushButton("Добавить контакт", tablePage);
    editButton = new QPushButton("Изменить", tablePage);
    deleteButton = new QPushButton("Удалить", tablePage);
    QPushButton *saveButton = new QPushButton("Сохранить", tablePage);
    QPushButton *loadButton = new QPushButton("Загрузить", tablePage);

    editButton->setEnabled(false);
    deleteButton->setEnabled(false);

    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(editButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(saveButton);
    buttonLayout->addWidget(loadButton);

    mainLayout->addLayout(buttonLayout);

    // Подключение сигналов
    connect(addButton, &QPushButton::clicked, this, &MainWindow::showAddForm);
    connect(editButton, &QPushButton::clicked, this, &MainWindow::showEditForm);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteContact);
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::saveToFile);
    connect(loadButton, &QPushButton::clicked, this, &MainWindow::loadFromFile);
    connect(clearSearchBtn, &QPushButton::clicked, this, &MainWindow::clearSearch);
    connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::searchContact);

    // Изменяем сигнал для выбора контакта
    connect(contactsTable->selectionModel(), &QItemSelectionModel::selectionChanged,
            this, &MainWindow::onContactSelected);
}

void MainWindow::setupFormPage() {
    formPage = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(formPage);

    // Заголовок
    QLabel *titleLabel = new QLabel("Данные контакта", formPage);
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(14);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);

    // Прокручиваемая область для формы
    QScrollArea *scrollArea = new QScrollArea(formPage);
    scrollArea->setWidgetResizable(true);
    QWidget *scrollContent = new QWidget();
    QFormLayout *formLayout = new QFormLayout(scrollContent);

    // Поля формы
    lastNameEdit = new QLineEdit(scrollContent);
    lastNameEdit->setPlaceholderText("Иванов");

    firstNameEdit = new QLineEdit(scrollContent);
    firstNameEdit->setPlaceholderText("Иван");

    middleNameEdit = new QLineEdit(scrollContent);
    middleNameEdit->setPlaceholderText("Иванович");

    addressCombo = new QComboBox(scrollContent);
    addressCombo->setEditable(true);
    addressCombo->setPlaceholderText("Выберите город или введите свой");
    QStringList cities = {
        "Москва", "Санкт-Петербург", "Новосибирск", "Екатеринбург",
        "Казань", "Нижний Новгород", "Челябинск", "Самара",
        "Омск", "Ростов-на-Дону", "Уфа", "Красноярск"
    };
    addressCombo->addItems(cities);

    birthdayEdit = new QDateEdit(scrollContent);
    birthdayEdit->setDisplayFormat("dd.MM.yyyy");
    birthdayEdit->setCalendarPopup(true);
    birthdayEdit->setDate(QDate::currentDate());
    birthdayEdit->setMaximumDate(QDate::currentDate());
    birthdayEdit->setMinimumDate(QDate(1900, 1, 1));

    emailEdit = new QLineEdit(scrollContent);
    emailEdit->setPlaceholderText("example@domain.com");
    connect(emailEdit, &QLineEdit::editingFinished, this, &MainWindow::autoCompleteEmail);

    // Добавление полей в форму
    formLayout->addRow("Фамилия:", lastNameEdit);
    formLayout->addRow("Имя:", firstNameEdit);
    formLayout->addRow("Отчество:", middleNameEdit);
    formLayout->addRow("Адрес:", addressCombo);
    formLayout->addRow("Дата рождения:", birthdayEdit);
    formLayout->addRow("Email:", emailEdit);

    QGroupBox *phonesGroup = new QGroupBox("Телефонные номера", scrollContent);
    phonesLayout = new QVBoxLayout(phonesGroup);

    // Просто кнопка добавления телефона (с типом уже в самой строке)
    QPushButton *addPhoneBtn = new QPushButton("+ Добавить телефон", phonesGroup);
    connect(addPhoneBtn, &QPushButton::clicked, this, &MainWindow::addPhoneLine);

    phonesLayout->addWidget(addPhoneBtn);
    formLayout->addRow(phonesGroup);

    scrollArea->setWidget(scrollContent);
    mainLayout->addWidget(scrollArea, 1);

    // Кнопки формы
    QHBoxLayout *formButtons = new QHBoxLayout();
    saveFormButton = new QPushButton("Сохранить", formPage);
    cancelFormButton = new QPushButton("Отмена", formPage);

    formButtons->addStretch();
    formButtons->addWidget(saveFormButton);
    formButtons->addWidget(cancelFormButton);

    mainLayout->addLayout(formButtons);

    // Подключение сигналов
    connect(saveFormButton, &QPushButton::clicked, this, &MainWindow::saveContact);
    connect(cancelFormButton, &QPushButton::clicked, this, &MainWindow::cancelForm);

    addPhoneLine();
}

// Показать форму для добавления
void MainWindow::showAddForm() {
    currentEditIndex = -1;
    clearForm();
    mainStack->setCurrentWidget(formPage);
}

// Показать форму для редактирования
void MainWindow::showEditForm() {
    // Получаем выбранную строку
    int currentRow = contactsTable->currentRow();
    if (currentRow < 0) {
        QMessageBox::warning(this, "Ошибка", "Выберите контакт для редактирования");
        return;
    }

    // Получаем индекс контакта из данных ячейки
    QTableWidgetItem *item = contactsTable->item(currentRow, 0);
    if (!item) return;

    int contactIndex = item->data(Qt::UserRole).toInt();

    if (contactIndex >= 0 && contactIndex < contacts.size()) {
        currentEditIndex = contactIndex;
        loadContactIntoForm(contactIndex);
        mainStack->setCurrentWidget(formPage);
    }
}

// Отмена редактирования/добавления
void MainWindow::cancelForm() {
    mainStack->setCurrentWidget(tablePage);
    clearForm();
}

void MainWindow::saveContact() {
    if (!validateAllFields()) {
        return;
    }

    Contact contact;
    contact.lastName = lastNameEdit->text().trimmed();
    contact.firstName = firstNameEdit->text().trimmed();
    contact.middleName = middleNameEdit->text().trimmed();
    contact.address = addressCombo->currentText().trimmed();
    contact.birthday = birthdayEdit->date();
    contact.email = emailEdit->text().trimmed();

    // Собираем телефоны с типами
    contact.phones.clear();
    for (QWidget *widget : phoneLineWidgets) {
        QComboBox *typeCombo = widget->findChild<QComboBox*>();
        QLineEdit *phoneEdit = widget->findChild<QLineEdit*>();

        if (typeCombo && phoneEdit && !phoneEdit->text().isEmpty()) {
            QString rawPhone = phoneEdit->text().trimmed();
            // Валидируем
            if (!validatePhoneField(phoneEdit->text())) {
                phoneEdit->setFocus();
                return;
            }

            QString cleanPhone = rawPhone;
            cleanPhone.remove(QRegularExpression("[\\s\\-\\(\\)]"));

            // Сохраняем с типом: "Тип: номер"
            QString phoneWithType = QString("%1: %2").arg(typeCombo->currentText()).arg(cleanPhone);
            contact.phones.append(phoneWithType);
        }
    }

    if (contact.phones.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Добавьте хотя бы один телефон");
        return;
    }

    if (currentEditIndex == -1) {
        contacts.append(contact);
        QMessageBox::information(this, "Успешно", "Контакт успешно добавлен");
    } else {
        if (currentEditIndex >= 0 && currentEditIndex < contacts.size()) {
            contacts[currentEditIndex] = contact;
            QMessageBox::information(this, "Успешно", "Контакт успешно обновлен");
        }
    }

    updateContactTable();
    mainStack->setCurrentWidget(tablePage);
    clearForm();
}
void MainWindow::deleteContact() {
    int currentRow = contactsTable->currentRow();
    if (currentRow < 0) {
        QMessageBox::warning(this, "Ошибка", "Выберите контакт для удаления");
        return;
    }

    // Получаем индекс контакта
    QTableWidgetItem *item = contactsTable->item(currentRow, 0);
    if (!item) return;

    int contactIndex = item->data(Qt::UserRole).toInt();

    if (contactIndex >= 0 && contactIndex < contacts.size()) {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Подтверждение", "Удалить выбранный контакт?", QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::Yes) {
            contacts.removeAt(contactIndex);
            updateContactTable();
            editButton->setEnabled(false);
            deleteButton->setEnabled(false);
            QMessageBox::information(this, "Успешно", "Контакт удален");
        }
    }
}

void MainWindow::onContactSelected() {
    bool hasSelection = !contactsTable->selectedItems().isEmpty();
    editButton->setEnabled(hasSelection);
    deleteButton->setEnabled(hasSelection);
}

void MainWindow::updateContactTable() {
    contactsTable->setSortingEnabled(false);
    contactsTable->setRowCount(0);

    for (int i = 0; i < contacts.size(); i++) {
        const Contact &contact = contacts[i];

        int row = contactsTable->rowCount();
        contactsTable->insertRow(row);

        QTableWidgetItem *lastNameItem = new QTableWidgetItem(contact.lastName);
        lastNameItem->setData(Qt::UserRole, i);
        contactsTable->setItem(row, 0, lastNameItem);

        contactsTable->setItem(row, 1, new QTableWidgetItem(contact.firstName));
        contactsTable->setItem(row, 2, new QTableWidgetItem(contact.middleName));
        contactsTable->setItem(row, 3, new QTableWidgetItem(contact.address));
        contactsTable->setItem(row, 4, new QTableWidgetItem(contact.birthday.toString("dd.MM.yyyy")));
        contactsTable->setItem(row, 5, new QTableWidgetItem(contact.email));

        // Телефоны уже содержат типы
        QTableWidgetItem *phonesItem = new QTableWidgetItem(contact.getPhonesString());
        phonesItem->setToolTip(contact.getPhonesString());
        contactsTable->setItem(row, 6, phonesItem);
    }

    contactsTable->setSortingEnabled(true);
}

void MainWindow::clearForm() {
    firstNameEdit->clear();
    lastNameEdit->clear();
    middleNameEdit->clear();
    addressCombo->setCurrentIndex(-1);
    addressCombo->clearEditText();
    birthdayEdit->setDate(QDate::currentDate());
    emailEdit->clear();

    // Очистка телефонных номеров
    for (QWidget *widget : phoneLineWidgets) {
        phonesLayout->removeWidget(widget);
        delete widget;
    }
    phoneLineWidgets.clear();
    // Добавляем один номер по умолчанию
    addPhoneLine();
}

void MainWindow::loadContactIntoForm(int index) {
    if (index >= 0 && index < contacts.size()) {
        const Contact &contact = contacts[index];

        lastNameEdit->setText(contact.lastName);
        firstNameEdit->setText(contact.firstName);
        middleNameEdit->setText(contact.middleName);
        addressCombo->setCurrentText(contact.address);
        birthdayEdit->setDate(contact.birthday);
        emailEdit->setText(contact.email);

        // Очистка старых телефонных полей
        for (QWidget *widget : phoneLineWidgets) {
            phonesLayout->removeWidget(widget);
            delete widget;
        }
        phoneLineWidgets.clear();

        // Добавление номеров из контакта
        for (const QString &phoneWithType : contact.phones) {
            addPhoneLine();

            if (!phoneLineWidgets.isEmpty()) {
                QWidget *lastWidget = phoneLineWidgets.last();
                QComboBox *typeCombo = lastWidget->findChild<QComboBox*>();
                QLineEdit *phoneEdit = lastWidget->findChild<QLineEdit*>();

                if (typeCombo && phoneEdit) {
                    // Парсим строку "Тип: номер"
                    int colonPos = phoneWithType.indexOf(":");
                    if (colonPos != -1) {
                        QString type = phoneWithType.left(colonPos).trimmed();
                        QString number = phoneWithType.mid(colonPos + 1).trimmed();

                        // Устанавливаем тип
                        int typeIndex = typeCombo->findText(type);
                        if (typeIndex >= 0) {
                            typeCombo->setCurrentIndex(typeIndex);
                        }
                        phoneEdit->setText(number);
                    }
                }
            }
        }
        // Если нет телефонов, добавляем одно поле
        if (phoneLineWidgets.isEmpty()) {
            addPhoneLine();
        }
    }
}


// Поиск
void MainWindow::searchContact() {
    QString search_text = searchEdit->text().trimmed();
    QString search_text_lower = search_text.toLower();
    int search_field = searchFieldsCombo->currentIndex();

    if (search_text.isEmpty()) {
        // Показываем все строки
        for (int i = 0; i < contactsTable->rowCount(); ++i) {
            contactsTable->setRowHidden(i, false);
        }
        return;
    }

    for (int i = 0; i < contactsTable->rowCount(); ++i) {
        const Contact &contact = contacts[contactsTable->item(i, 0)->data(Qt::UserRole).toInt()];
        bool found = false;

        switch (search_field) {
        case 0: // все поля
            found = searchInAllFields(contact, search_text_lower);
            break;
        case 1: // Фамилия
            found = contact.lastName.toLower().startsWith(search_text_lower);
            break;
        case 2: // Имя
            found = contact.firstName.toLower().startsWith(search_text_lower);
            break;
        case 3: // Отчество
            found = contact.middleName.toLower().startsWith(search_text_lower);
            break;
        case 4: // Адрес
            found = contact.address.toLower().contains(search_text_lower);
            break;
        case 5: // Email
            found = contact.email.toLower().contains(search_text_lower);
            break;
        case 6: // Телефон
            found = searchInPhones(contact, search_text_lower);
            break;
        case 7: // Дата рождения
            found = contact.birthday.toString("dd.MM.yyyy").contains(search_text);
            break;
        }

        contactsTable->setRowHidden(i, !found);
    }
}

void MainWindow::clearSearch() {
    searchEdit->clear();

    // Для QTableWidget:
    for (int i = 0; i < contactsTable->rowCount(); ++i) {
        contactsTable->setRowHidden(i, false);
    }
}

bool MainWindow::searchInAllFields(const Contact &contact, const QString &searchText) {
    if (contact.lastName.toLower().contains(searchText) ||
        contact.firstName.toLower().contains(searchText) ||
        contact.middleName.toLower().contains(searchText) ||
        contact.address.toLower().contains(searchText) ||
        contact.email.toLower().contains(searchText) ||
        contact.birthday.toString("dd.MM.yyyy").contains(searchText)) {
        return true;
    }

    return searchInPhones(contact, searchText);
}

bool MainWindow::searchInPhones(const Contact &contact, const QString &searchText) {
    for (const QString &phoneWithType : contact.phones) {
        if (phoneWithType.toLower().contains(searchText)) {
            return true;
        }
    }
    return false;
}

// Валидация
bool MainWindow::validateNameField(const QString &text, const QString &fieldName) {
    if (text.isEmpty()) {
        if (fieldName == "Отчество") return true;
        QMessageBox::warning(this, "Ошибка", fieldName + " не может быть пустым");
        return false;
    }

    QString trimmed = text.trimmed();
    QRegularExpression regex("^[A-ZА-ЯЁ][a-zа-яё\\s\\-]*[a-zа-яё]$");

    if (!regex.match(trimmed).hasMatch()) {
        QMessageBox::warning(this, "Ошибка", fieldName + " должен:\n"
                                         "- Начинаться с заглавной буквы\n"
                                         "- Содержать только буквы, цифры, пробелы и дефисы\n"
                                         "- Не начинаться и не заканчиваться дефисом\n"
                                         "- Не заканчиваться пробелом");
        return false;
    }

    return true;
}

bool MainWindow::validateEmailField(const QString &email) {
    if (email.isEmpty()) return true;

    QString trimmed = email.trimmed();
    QRegularExpression regex("^[a-zA-Z0-9]+([ ._-]?[a-zA-Z0-9]+)*@[a-zA-Z0-9]+([.]?[a-zA-Z0-9]+)*\\.[a-zA-Z]{2,}$");

    if (!regex.match(trimmed).hasMatch()) {
        QMessageBox::warning(this, "Ошибка",
                             "Email должен быть в формате:\n"
                             "username@domain.com\n"
                             "И содержать только латинские буквы и цифры");
        return false;
    }

    return true;
}

bool MainWindow::validatePhoneField(const QString &phone) {
    if (phone.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите номер телефона");
        return false;
    }
    int openCount = 0;
    int closeCount = 0;
    bool inParentheses = false;

    for (int i = 0; i < phone.length(); ++i) {
        QChar ch = phone[i];

        if (ch == '(') {
            openCount++;
            inParentheses = true;
        }
        else if (ch == ')') {
            closeCount++;
            if (!inParentheses) {
                QMessageBox::warning(this, "Ошибка", "Некорректное расположение скобок");
                return false;
            }
            inParentheses = false;
        }
    }

    if (openCount != closeCount) {
        QMessageBox::warning(this, "Ошибка", QString("Непарные скобки!\n"));
        return false;
    }
    QString cleaned = phone;
    cleaned.remove(' ');
    if (cleaned.indexOf(')') < cleaned.indexOf('(') && cleaned.indexOf('(') != -1 && cleaned.indexOf(')') != -1) {
        QMessageBox::warning(this, "Ошибка", "Некорректный порядок скобок: закрывающая скобка перед открывающей");
        return false;
    }

    QString digitsOnly = phone;
    digitsOnly.remove(QRegularExpression("[^0-9]"));

    if (digitsOnly.length() < 10) {
        QMessageBox::warning(this, "Ошибка", QString("Слишком мало цифр: %1. Нужно минимум 10 цифр.").arg(digitsOnly.length()));
        return false;
    }
    if (digitsOnly.length() > 12) {
        QMessageBox::warning(this, "Ошибка", QString("Слишком много цифр: %1. Максимум 12 цифр.").arg(digitsOnly.length()));
        return false;
    }
    QRegularExpression validChars("^[0-9\\+\\-\\(\\)\\s]+$"); // цифры знак +- () и пробелы
    if (!validChars.match(phone).hasMatch()) {
        QMessageBox::warning(this, "Ошибка", "Номер может содержать только цифры, +, -, (, ) и пробелы");
        return false;
    }

    return true;
}

bool MainWindow::validateAllFields() {
    QString lastName = lastNameEdit->text().trimmed();
    QString firstName = firstNameEdit->text().trimmed();
    QString middleName = middleNameEdit->text().trimmed();

    lastNameEdit->setText(lastName);
    firstNameEdit->setText(firstName);
    middleNameEdit->setText(middleName);

    if (!validateNameField(lastName, "Фамилия")) return false;
    if (!validateNameField(firstName, "Имя")) return false;
    if (!middleName.isEmpty() && !validateNameField(middleName, "Отчество")) return false;

    QString email = emailEdit->text().trimmed();
    emailEdit->setText(email);
    if (!email.isEmpty() && !validateEmailField(email)) return false;

    bool hasValidPhone = false;
    for (QWidget *widget : phoneLineWidgets) {
        QLineEdit *phoneEdit = widget->findChild<QLineEdit*>();
        if (phoneEdit && !phoneEdit->text().isEmpty()) {
            hasValidPhone = true;
            if (!validatePhoneField(phoneEdit->text())) {
                phoneEdit->setFocus();
                return false;
            }
        }
    }

    if (!hasValidPhone) {
        QMessageBox::warning(this, "Ошибка", "Добавьте хотя бы один телефонный номер");
        return false;
    }

    return true;
}


// Работа с телефонными номерами
void MainWindow::addPhoneLine() {
    QWidget *phoneWidget = new QWidget();
    QHBoxLayout *phoneLayout = new QHBoxLayout(phoneWidget);
    phoneLayout->setContentsMargins(0, 0, 0, 0);

    QComboBox *typeCombo = new QComboBox();
    typeCombo->addItems({"Рабочий", "Домашний", "Служебный"});
    typeCombo->setFixedWidth(100);

    QLineEdit *phoneEdit = new QLineEdit();
    phoneEdit->setPlaceholderText("+7 812 1234567");

    QPushButton *removeBtn = new QPushButton("✕");
    removeBtn->setFixedSize(25, 25);
    removeBtn->setProperty("phoneWidget", QVariant::fromValue(phoneWidget));

    connect(removeBtn, &QPushButton::clicked, this, &MainWindow::removePhoneLine);

    phoneLayout->addWidget(typeCombo);
    phoneLayout->addWidget(phoneEdit, 1);
    phoneLayout->addWidget(removeBtn);

    phonesLayout->insertWidget(phonesLayout->count() - 1, phoneWidget);
    phoneLineWidgets.append(phoneWidget);
}
void MainWindow::removePhoneLine() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (btn) {
        QWidget *phoneWidget = btn->property("phoneWidget").value<QWidget*>();

        if (phoneWidget) {
            phonesLayout->removeWidget(phoneWidget);

            // Удаляем из списка
            phoneLineWidgets.removeOne(phoneWidget);

            // Удаляем сам виджет
            delete phoneWidget;

            // Если удалили все номера, добавляем один
            if (phoneLineWidgets.isEmpty()) {
                addPhoneLine();
            }
        }
    }
}

void MainWindow::autoCompleteEmail() {
    QString email = emailEdit->text().trimmed();
    if (!email.isEmpty() && !email.contains('@')) {
        emailEdit->setText(email + "@gmail.com");
        emailEdit->setCursorPosition(email.length());
    }
}

// Работа с файлами
void MainWindow::saveToFile() {
    QString filename = QFileDialog::getSaveFileName(this, "Сохранить контакты","contacts.json", "JSON Files (*.json)");
    if (!filename.isEmpty()) {
        saveContacts(filename);
    }
}

void MainWindow::loadFromFile() {
    QString filename = QFileDialog::getOpenFileName(this, "Загрузить контакты", "", "JSON Files (*.json)");
    if (!filename.isEmpty()) {
        loadContacts(filename);
    }
}

void MainWindow::saveContacts(const QString &filename) {
    QJsonArray contactsArray;

    for (const Contact &contact : contacts) {
        QJsonObject contactObject;
        contactObject["lastName"] = contact.lastName;
        contactObject["firstName"] = contact.firstName;
        contactObject["middleName"] = contact.middleName;
        contactObject["address"] = contact.address;
        contactObject["birthday"] = contact.birthday.toString("yyyy-MM-dd");
        contactObject["email"] = contact.email;

        QJsonArray phonesArray;
        for (const QString &phoneWithType : contact.phones) {
            phonesArray.append(phoneWithType);
        }
        contactObject["phones"] = phonesArray;
        contactsArray.append(contactObject);
    }

    QJsonDocument doc(contactsArray);
    QFile file(filename);

    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        QMessageBox::information(this, "Успешно", QString("Сохранено %1 контактов").arg(contacts.size()));
    } else {
        QMessageBox::warning(this, "Ошибка", "Не удалось сохранить файл");
    }
}

void MainWindow::loadContacts(const QString &filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл");
        return;
    }

    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);

    if (doc.isNull() || !doc.isArray()) {
        QMessageBox::warning(this, "Ошибка", "Неверный формат файла");
        return;
    }

    QJsonArray contactsArray = doc.array();
    contacts.clear();

    for (const QJsonValue &value : contactsArray) {
        QJsonObject contactObject = value.toObject();
        Contact contact;

        contact.lastName = contactObject["lastName"].toString();
        contact.firstName = contactObject["firstName"].toString();
        contact.middleName = contactObject["middleName"].toString();
        contact.address = contactObject["address"].toString();
        contact.email = contactObject["email"].toString();

        QString birthdayStr = contactObject["birthday"].toString();
        contact.birthday = QDate::fromString(birthdayStr, "yyyy-MM-dd");

        // Загружаем телефоны
        QJsonArray phonesArray = contactObject["phones"].toArray();
        contact.phones.clear(); // Очищаем список телефонов

        for (const QJsonValue &phoneValue : phonesArray) {
            contact.phones.append(phoneValue.toString());
        }

        contacts.append(contact);
    }

    updateContactTable();
    QMessageBox::information(this, "Успешно", QString("Загружено %1 контактов").arg(contacts.size()));
}
