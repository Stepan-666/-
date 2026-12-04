#include "mainwindow.hpp"
#include "vinyl.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QSpinBox>
#include <QComboBox>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QFileInfo>
#include <QCoreApplication>

class VinylDialog : public QDialog
{
public:
    QLineEdit *artistEdit;
    QLineEdit *albumEdit;
    QLineEdit *genreEdit;
    QSpinBox *yearEdit;
    QComboBox *conditionEdit;
    ApiClient *api;

    explicit VinylDialog(ApiClient *apiClient, QWidget *parent = nullptr) : QDialog(parent), api(apiClient)
    {
        setWindowTitle("Виниловая пластинка");
        artistEdit = new QLineEdit(this);
        albumEdit = new QLineEdit(this);
        genreEdit = new QLineEdit(this);
        yearEdit = new QSpinBox(this);
        yearEdit->setRange(1900, 2100);
        yearEdit->setValue(2000);
        conditionEdit = new QComboBox(this);
        conditionEdit->addItems({"Отличное", "Хорошее", "Удовлетворительное", "Плохое"});

        QFormLayout *form = new QFormLayout;
        form->addRow("Исполнитель:", artistEdit);
        form->addRow("Альбом:", albumEdit);
        form->addRow("Год выпуска:", yearEdit);
        form->addRow("Жанр:", genreEdit);
        form->addRow("Состояние:", conditionEdit);

        QPushButton *apiButton = new QPushButton("Найти год через MusicBrainz", this);
        QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);

        connect(api, &ApiClient::infoFound, this, [this](int year) {
            yearEdit->setValue(year);
            QMessageBox::information(this, "MusicBrainz", "Год выпуска получен.");
        });
        connect(api, &ApiClient::failed, this, [this](const QString &message) {
            QMessageBox::warning(this, "MusicBrainz", message);
        });
        connect(apiButton, &QPushButton::clicked, this, [this]() {
            if (artistEdit->text().trimmed().isEmpty() || albumEdit->text().trimmed().isEmpty()) {
                QMessageBox::information(this, "MusicBrainz", "Сначала заполните исполнителя и название альбома.");
                return;
            }
            api->searchAlbum(artistEdit->text().trimmed(), albumEdit->text().trimmed());
        });
        connect(buttons, &QDialogButtonBox::accepted, this, [this]() {
            if (artistEdit->text().trimmed().isEmpty() || albumEdit->text().trimmed().isEmpty()) {
                QMessageBox::warning(this, "Ошибка", "Заполните исполнителя и название альбома.");
                return;
            }
            accept();
        });
        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->addLayout(form);
        layout->addWidget(apiButton);
        layout->addWidget(buttons);
    }

    Vinyl toVinyl() const
    {
        return Vinyl(artistEdit->text().trimmed(), albumEdit->text().trimmed(), yearEdit->value(),
                     genreEdit->text().trimmed(), conditionEdit->currentText());
    }

    void setVinyl(const Vinyl &vinyl)
    {
        artistEdit->setText(vinyl.getArtist());
        albumEdit->setText(vinyl.getAlbum());
        yearEdit->setValue(vinyl.getYear());
        genreEdit->setText(vinyl.getGenre());
        conditionEdit->setCurrentText(vinyl.getCondition());
    }
};

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    dataFile = CATALOG_PATH;
    if (!catalog.load(dataFile))
        QMessageBox::warning(this, "Файл каталога", "Не удалось прочитать catalog.json. Будет показан пустой каталог.");
    createInterface();
    updateTable();
}

void MainWindow::createInterface()
{
    setWindowTitle("Каталог виниловых пластинок");
    resize(900, 560);
    setStyleSheet("QHeaderView::section { background-color: #cbd8e8; padding: 5px; }"
                  "QPushButton { background-color: #547ca8; color: white; padding: 7px; border-radius: 4px; }");

    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout *layout = new QVBoxLayout(central);
    QLabel *title = new QLabel("Моя коллекция виниловых пластинок", central);
    title->setStyleSheet("font-size:22px;font-weight:bold;color:#18304e;");
    searchEdit = new QLineEdit(central);
    searchEdit->setPlaceholderText("Поиск по исполнителю или альбому...");

    table = new QTableWidget(central);
    table->setColumnCount(5);
    table->setAlternatingRowColors(false);
    table->setHorizontalHeaderLabels({"Исполнитель", "Альбом", "Год", "Жанр", "Состояние"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    QPushButton *addButton = new QPushButton("Добавить", central);
    QPushButton *editButton = new QPushButton("Изменить", central);
    QPushButton *deleteButton = new QPushButton("Удалить", central);
    QHBoxLayout *buttons = new QHBoxLayout;
    buttons->addWidget(addButton);
    buttons->addWidget(editButton);
    buttons->addWidget(deleteButton);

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
    for (int i = 0; i < catalog.count(); ++i) {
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

int MainWindow::getSelectedIndex() const
{
    int row = table->currentRow();
    if (row < 0 || !table->item(row, 0))
        return -1;
    return table->item(row, 0)->data(Qt::UserRole).toInt();
}

void MainWindow::addVinyl()
{
    VinylDialog dialog(&api, this);
    if (dialog.exec() == QDialog::Accepted) {
        catalog.addVinyl(dialog.toVinyl());
        if (!catalog.save(dataFile))
            QMessageBox::warning(this, "Ошибка", "Не удалось сохранить каталог.");
        updateTable();
    }
}

void MainWindow::editVinyl()
{
    int index = getSelectedIndex();
    if (index < 0) {
        QMessageBox::warning(this, "Ошибка", "Выберите пластинку.");
        return;
    }
    VinylDialog dialog(&api, this);
    dialog.setWindowTitle("Изменение пластинки");
    dialog.setVinyl(catalog.getVinyl(index));
    if (dialog.exec() == QDialog::Accepted) {
        catalog.editVinyl(index, dialog.toVinyl());
        if (!catalog.save(dataFile))
            QMessageBox::warning(this, "Ошибка", "Не удалось сохранить каталог.");
        updateTable();
    }
}

void MainWindow::deleteVinyl()
{
    int index = getSelectedIndex();
    if (index < 0) {
        QMessageBox::warning(this, "Ошибка", "Выберите пластинку.");
        return;
    }
    if (QMessageBox::question(this, "Удаление", "Удалить выбранную пластинку?",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        catalog.deleteVinyl(index);
        if (!catalog.save(dataFile))
            QMessageBox::warning(this, "Ошибка", "Не удалось сохранить каталог.");
        updateTable();
    }
}

void MainWindow::searchVinyls(const QString &text)
{
    QVector<int> found = catalog.search(text);
    for (int row = 0; row < table->rowCount(); ++row) {
        int index = table->item(row, 0)->data(Qt::UserRole).toInt();
        table->setRowHidden(row, !found.contains(index));
    }
}