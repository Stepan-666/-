#include "mainwindow.hpp"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QSpinBox>
#include <QComboBox>
#include <QHeaderView>
#include <QCoreApplication>
#include <QDialogButtonBox>

class VinylDialog : public QDialog
{
public:
    QLineEdit *artistEdit;
    QLineEdit *albumEdit;
    QSpinBox *yearEdit;
    QLineEdit *genreEdit;
    QComboBox *conditionEdit;

    VinylDialog(QWidget *parent = nullptr) : QDialog(parent)
    {
        setWindowTitle("Виниловая пластинка");
        artistEdit = new QLineEdit();
        albumEdit = new QLineEdit();
        yearEdit = new QSpinBox();
        yearEdit->setRange(1900, 2100);
        yearEdit->setValue(2000);
        genreEdit = new QLineEdit();
        conditionEdit = new QComboBox();
        conditionEdit->addItems({
            "Отличное",
            "Хорошее",
            "Удовлетворительное",
            "Плохое"
        });

        QFormLayout *form = new QFormLayout();
        form->addRow("Исполнитель:", artistEdit);
        form->addRow("Альбом:", albumEdit);
        form->addRow("Год выпуска:", yearEdit);
        form->addRow("Жанр:", genreEdit);
        form->addRow("Состояние:", conditionEdit);
        QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
      
        connect(buttons, &QDialogButtonBox::accepted,
                this, [this]()
        {
            if (artistEdit->text().trimmed().isEmpty() || albumEdit->text().trimmed().isEmpty())
            {
                QMessageBox::warning(this, "Ошибка", "Заполните исполнителя и название альбома.");
                return;
            }
            accept();
        });

        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->addLayout(form);
        layout->addWidget(buttons);
    }
};

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent)
{
    catalogFile = QCoreApplication::applicationDirPath() + "/catalog.json";
    createInterface();

    if (!catalog.load(catalogFile))
    {
        QMessageBox::warning(this, "Ошибка", "Не удалось прочитать файл каталога.");
    }
    updateTable();
}

void MainWindow::createInterface()
{
    setWindowTitle("Каталог виниловых пластинок");
    resize(850, 500);
    setStyleSheet(""
    "QHeaderView::section { background-color: #cbd8e8; padding: 5px; }"
    "QPushButton { background-color: #547ca8; color: white; padding: 7px; border-radius: 4px; }"
    "");

    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QLabel *title = new QLabel("Моя коллекция виниловых пластинок");
    title->setAlignment(Qt::AlignCenter);
    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Поиск по исполнителю или названию альбома...");
  
    table = new QTableWidget();
    table->setColumnCount(5);
    table->setAlternatingRowColors(true);
    table->setHorizontalHeaderLabels({"Исполнитель", "Альбом", "Год", "Жанр", "Состояние"});
  
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    QPushButton *addButton = new QPushButton("Добавить");
    QPushButton *editButton = new QPushButton("Изменить");
    QPushButton *deleteButton = new QPushButton("Удалить");

    QHBoxLayout *buttons = new QHBoxLayout();
    buttons->addWidget(addButton);
    buttons->addWidget(editButton);
    buttons->addWidget(deleteButton);

    QVBoxLayout *layout = new QVBoxLayout(central);
    layout->addWidget(title);
    layout->addWidget(searchEdit);
    layout->addWidget(table);
    layout->addLayout(buttons);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::addVinyl);
    connect(editButton, &QPushButton::clicked, this, &MainWindow::editVinyl);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteVinyl);
    connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::searchVinyls);
}

void MainWindow::updateTable()
{
    table->setRowCount(0);
    for (int i = 0; i < catalog.count(); i++)
    {
        Vinyl vinyl = catalog.getVinyl(i);
        int row = table->rowCount();
        table->insertRow(row);
        QTableWidgetItem *artist = new QTableWidgetItem(vinyl.getArtist());

        artist->setData(Qt::UserRole, i);
        table->setItem(row, 0, artist);
        table->setItem(row, 1, new QTableWidgetItem(vinyl.getAlbum()));
        table->setItem(row, 2, new QTableWidgetItem(QString::number(vinyl.getYear())));
        table->setItem(row, 3, new QTableWidgetItem(vinyl.getGenre()));
        table->setItem(row, 4, new QTableWidgetItem(vinyl.getCondition()));
    }
    searchVinyls(searchEdit->text());
}

int MainWindow::getSelectedIndex()
{
    int row = table->currentRow();
    if (row < 0 || table->item(row, 0) == nullptr)
    {
        return -1;
    }
    return table->item(row, 0)->data(Qt::UserRole).toInt();
}

void MainWindow::saveCatalog()
{
    if (!catalog.save(catalogFile))
    {
        QMessageBox::warning(this, "Ошибка", "Не удалось сохранить каталог.");
    }
}

void MainWindow::addVinyl()
{
    VinylDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted)
    {
        Vinyl vinyl(
            dialog.artistEdit->text().trimmed(),
            dialog.albumEdit->text().trimmed(),
            dialog.yearEdit->value(),
            dialog.genreEdit->text().trimmed(),
            dialog.conditionEdit->currentText()
        );
        catalog.addVinyl(vinyl);
        saveCatalog();
        updateTable();
    }
}

void MainWindow::editVinyl()
{
    int index = getSelectedIndex();
    if (index < 0 || index >= catalog.count())
    {
        QMessageBox::warning(this, "Ошибка", "Выберите пластинку.");
        return;
    }

    Vinyl oldVinyl = catalog.getVinyl(index);
    VinylDialog dialog(this);

    dialog.setWindowTitle("Изменение пластинки");
    dialog.artistEdit->setText(oldVinyl.getArtist());
    dialog.albumEdit->setText(oldVinyl.getAlbum());
    dialog.yearEdit->setValue(oldVinyl.getYear());
    dialog.genreEdit->setText(oldVinyl.getGenre());
    dialog.conditionEdit->setCurrentText(oldVinyl.getCondition());

    if (dialog.exec() == QDialog::Accepted)
    {
        Vinyl newVinyl(
            dialog.artistEdit->text().trimmed(),
            dialog.albumEdit->text().trimmed(),
            dialog.yearEdit->value(),
            dialog.genreEdit->text().trimmed(),
            dialog.conditionEdit->currentText()
        );
        if (catalog.editVinyl(index, newVinyl))
        {
            saveCatalog();
            updateTable();
        }
    }
}

void MainWindow::deleteVinyl()
{
    int index = getSelectedIndex();
    if (index < 0 || index >= catalog.count())
    {
        QMessageBox::warning(this, "Ошибка", "Выберите пластинку.");
        return;
    }

    QMessageBox::StandardButton answer = QMessageBox::question(this, "Удаление", 
    "Удалить выбранную пластинку?", QMessageBox::Yes | QMessageBox::No);

    if (answer == QMessageBox::Yes)
    {
        catalog.deleteVinyl(index);
        saveCatalog();
        updateTable();
    }
}

void MainWindow::searchVinyls(const QString &text)
{
    QVector<int> found = catalog.search(text);
    for (int row = 0; row < table->rowCount(); row++)
    {
        int index = table->item(row, 0)->data(Qt::UserRole).toInt();
        table->setRowHidden(row, !found.contains(index));
    }
}