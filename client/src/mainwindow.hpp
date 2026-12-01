#pragma once
#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include "client.hpp"
class MainWindow : public QMainWindow
{
    Q_OBJECT
private:
    QTableWidget *table;
    QLineEdit *searchEdit;
    CatalogClient client;
    void createInterface();
    void updateTable();
    int getSelectedIndex();
private slots:
    void addVinyl();
    void editVinyl();
    void deleteVinyl();
    void searchVinyls(const QString &text);
public:
    MainWindow(QWidget *parent = nullptr);
};