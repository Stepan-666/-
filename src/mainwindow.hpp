#pragma once

#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include "catalog.hpp"
#include "apiclient.hpp"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QTableWidget *table;
    QLineEdit *searchEdit;
    Catalog catalog;
    ApiClient api;
    QString dataFile;

    void createInterface();
    void updateTable();
    int getSelectedIndex() const;

private slots:
    void addVinyl();
    void editVinyl();
    void deleteVinyl();
    void searchVinyls(const QString &text);
};