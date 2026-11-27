#include "mainwindow.h"

#include <QFileDialog>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableView>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setupUi();
    connectDatabase("myDB.sqlite");
}

MainWindow::~MainWindow() {
    if (m_db.isOpen()) {
        m_db.close();
    }
}

void MainWindow::setupUi() {
    setWindowTitle("Лабораторная работа №8 — СУБД (SQLite + Qt)");
    resize(750, 450);

    auto *central = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(central);

    auto *topLayout = new QHBoxLayout();

    m_tableView = new QTableView(this);
    m_tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    topLayout->addWidget(m_tableView, 3);

    auto *formLayout = new QVBoxLayout();

    auto *btnOpenDb = new QPushButton("Открыть / создать БД", this);
    formLayout->addWidget(btnOpenDb);
    formLayout->addSpacing(10);

    formLayout->addWidget(new QLabel("ID:", this));
    m_editId = new QLineEdit(this);
    formLayout->addWidget(m_editId);

    formLayout->addWidget(new QLabel("Name:", this));
    m_editName = new QLineEdit(this);
    formLayout->addWidget(m_editName);

    formLayout->addWidget(new QLabel("Year:", this));
    m_editYear = new QLineEdit(this);
    formLayout->addWidget(m_editYear);

    auto *btnAdd = new QPushButton("Добавить запись", this);
    auto *btnDel = new QPushButton("Удалить запись по ID", this);
    formLayout->addWidget(btnAdd);
    formLayout->addWidget(btnDel);
    formLayout->addStretch();

    topLayout->addLayout(formLayout, 1);
    mainLayout->addLayout(topLayout);

    auto *bottomLayout = new QHBoxLayout();
    auto *btnAll = new QPushButton("Вывести все (без сортировки)", this);
    auto *btnSort = new QPushButton("Сортировать (по Year)", this);
    auto *btnFilter1 = new QPushButton("Год > 2000", this);
    auto *btnFilter2 = new QPushButton("Год < 2001", this);

    bottomLayout->addWidget(btnAll);
    bottomLayout->addWidget(btnSort);
    bottomLayout->addWidget(btnFilter1);
    bottomLayout->addWidget(btnFilter2);
    mainLayout->addLayout(bottomLayout);

    setCentralWidget(central);

    connect(btnOpenDb, &QPushButton::clicked, this, &MainWindow::onOpenOrCreateDb);
    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::onAddRecord);
    connect(btnDel, &QPushButton::clicked, this, &MainWindow::onDeleteRecord);
    connect(btnAll, &QPushButton::clicked, this, &MainWindow::onShowAll);
    connect(btnSort, &QPushButton::clicked, this, &MainWindow::onShowSorted);
    connect(btnFilter1, &QPushButton::clicked, this, &MainWindow::onFilter1);
    connect(btnFilter2, &QPushButton::clicked, this, &MainWindow::onFilter2);
}

bool MainWindow::connectDatabase(const QString &dbPath) {
    if (m_db.isOpen()) {
        m_db.close();
    }

    if (!QSqlDatabase::contains("main_conn")) {
        m_db = QSqlDatabase::addDatabase("QSQLITE", "main_conn");
    } else {
        m_db = QSqlDatabase::database("main_conn");
    }

    m_db.setDatabaseName(dbPath);
    if (!m_db.open()) {
        QMessageBox::critical(this, "Ошибка БД", m_db.lastError().text());
        return false;
    }

    if (!m_db.tables().contains("Person")) {
        QSqlQuery query(m_db);
        query.exec("CREATE TABLE Person (ID INTEGER PRIMARY KEY, Name TEXT, Year INTEGER);");
        query.exec("INSERT INTO Person (ID, Name, Year) VALUES (1, 'Ann', 2000);");
        query.exec("INSERT INTO Person (ID, Name, Year) VALUES (2, 'Jim', 2003);");
    }

    delete m_model;
    m_model = new QSqlTableModel(this, m_db);
    m_model->setTable("Person");
    m_model->setEditStrategy(QSqlTableModel::OnFieldChange);
    m_model->select();

    m_tableView->setModel(m_model);
    return true;
}

void MainWindow::onOpenOrCreateDb() {
    QString path = QFileDialog::getSaveFileName(
        this, "Выбрать или создать базу данных", "", "SQLite DB (*.sqlite *.db);;All Files (*)"
    );
    if (!path.isEmpty()) {
        connectDatabase(path);
    }
}

void MainWindow::onAddRecord() {
    if (m_editId->text().isEmpty() || m_editName->text().isEmpty() || m_editYear->text().isEmpty()) {
        QMessageBox::warning(this, "Внимание", "Заполните все поля (ID, Name, Year).");
        return;
    }

    QSqlQuery query(m_db);
    query.prepare("INSERT INTO Person (ID, Name, Year) VALUES (:id, :name, :year);");
    query.bindValue(":id", m_editId->text().toInt());
    query.bindValue(":name", m_editName->text());
    query.bindValue(":year", m_editYear->text().toInt());

    if (!query.exec()) {
        QMessageBox::warning(this, "Ошибка добавления", query.lastError().text());
        return;
    }

    m_editId->clear();
    m_editName->clear();
    m_editYear->clear();
    m_model->select();
}

void MainWindow::onDeleteRecord() {
    if (m_editId->text().isEmpty()) {
        QMessageBox::warning(this, "Внимание", "Введите ID записи для удаления.");
        return;
    }

    QSqlQuery query(m_db);
    query.prepare("DELETE FROM Person WHERE ID = :id;");
    query.bindValue(":id", m_editId->text().toInt());

    if (!query.exec()) {
        QMessageBox::warning(this, "Ошибка удаления", query.lastError().text());
        return;
    }

    m_editId->clear();
    m_model->select();
}

void MainWindow::onShowAll() {
    m_model->setFilter("");
    m_model->setSort(-1, Qt::AscendingOrder);
    m_model->select();
}

void MainWindow::onShowSorted() {
    m_model->setFilter("");
    m_model->setSort(2, Qt::AscendingOrder);
    m_model->select();
}

void MainWindow::onFilter1() {
    m_model->setFilter("Year > 2000");
    m_model->select();
}

void MainWindow::onFilter2() {
    m_model->setFilter("Year < 2001");
    m_model->select();
}
