#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtSql>

class QTableView;
class QLineEdit;
class QPushButton;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onOpenOrCreateDb();
    void onAddRecord();
    void onDeleteRecord();
    void onShowAll();
    void onShowSorted();
    void onFilter1();
    void onFilter2();

private:
    void setupUi();
    bool connectDatabase(const QString &dbPath);

    QSqlDatabase m_db;
    QSqlTableModel *m_model = nullptr;

    QTableView *m_tableView = nullptr;
    QLineEdit *m_editId = nullptr;
    QLineEdit *m_editName = nullptr;
    QLineEdit *m_editYear = nullptr;
};

#endif
