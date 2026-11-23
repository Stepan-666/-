#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include "catalog.hpp"

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    QTableWidget *table;
    QLineEdit *searchEdit;
    Catalog catalog;
    QString catalogFile;

    void createInterface();
    void updateTable();
    void saveCatalog();
    int getSelectedIndex();

private slots:
    void addVinyl();
    void editVinyl();
    void deleteVinyl();
    void searchVinyls(const QString &text);

public:
    MainWindow(QWidget *parent = nullptr);
};