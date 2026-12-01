#include "mainwindow.hpp"
#include "apiclient.hpp"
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
#include <QJsonObject>
#include <QJsonArray>
#include <QLineEdit>
#include <QTableWidget>
#include <QTableWidgetItem>

class VinylDialog : public QDialog
{
public:
    QLineEdit *artistEdit;
    QLineEdit *albumEdit;
    QLineEdit *genreEdit;
    QSpinBox *yearEdit;
    QComboBox *conditionEdit;

    VinylDialog(QWidget (*parent) = nullptr) : QDialog(parent)
    {
        setWindowTitle("Виниловая пластинка");
        artistEdit = new QLineEdit();
        albumEdit = new QLineEdit();
        genreEdit = new QLineEdit();
        yearEdit = new QSpinBox();
        yearEdit->setRange(1900, 2100);
        yearEdit->setValue(2000);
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

        QPushButton *apiButton = new QPushButton("Найти альбом через API");
        QDialogButtonBox (*buttons) = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

        ApiClient *api = new ApiClient(this);
        connect(api, &ApiClient::infoFound, this, [this](int year, const QString &genre) 
        {
            yearEdit->setValue(year);
            genreEdit->setText(genre);
            QMessageBox::information(this, "API", "Информация об альбоме получена.");
        });

        connect(api, &ApiClient::failed, this, [this](const QString &error)
        {
            QMessageBox::warning(this, "API", error);
        });

        connect(apiButton, &QPushButton::clicked, this, [this, api]() {
            if (artistEdit->text().trimmed().isEmpty() ||
                albumEdit->text().trimmed().isEmpty()) 
            {
                QMessageBox::information(this, "API", "Сначала заполните исполнителя и название альбома.");
                return;
            }

            api->searchAlbum(artistEdit->text().trimmed(), albumEdit->text().trimmed());
        });

        connect(buttons, &QDialogButtonBox::accepted, this, [this]()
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
        layout->addWidget(apiButton);
        layout->addWidget(buttons);
    }

    QJsonObject toJson() const
    {
        QJsonObject record;
        record["artist"] = artistEdit->text().trimmed();
        record["album"] = albumEdit->text().trimmed();
        record["year"] = yearEdit->value();
        record["genre"] = genreEdit->text().trimmed();
        record["condition"] = conditionEdit->currentText();

        return record;
    }

    void setRecord(const QJsonObject &record)
    {
        artistEdit->setText(record["artist"].toString());
        albumEdit->setText(record["album"].toString());
        yearEdit->setValue(record["year"].toInt());
        genreEdit->setText(record["genre"].toString());
        conditionEdit->setCurrentText(record["condition"].toString());
    }
};

MainWindow::MainWindow(QWidget (*parent)) : QMainWindow(parent)
{
    createInterface();
    updateTable();
}

void MainWindow::createInterface()
{
    setWindowTitle("Каталог виниловых пластинок");
    resize(900, 560);
    setStyleSheet(
        "QHeaderView::section { background-color: #cbd8e8; padding: 5px; }"
        "QPushButton { background-color: #547ca8; color: white; padding: 7px; border-radius: 4px; }"
    );

    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout *layout = new QVBoxLayout(central);
    QLabel *title = new QLabel("Моя коллекция виниловых пластинок");
    title->setStyleSheet("font-size:22px;font-weight:bold;color:#18304e;");

    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Поиск по исполнителю или альбому...");

    table = new QTableWidget();
    table->setColumnCount(5);
    table->setAlternatingRowColors(false);
    table->setHorizontalHeaderLabels({
        "Исполнитель",
        "Альбом",
        "Год",
        "Жанр",
        "Состояние"
    });

    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    QPushButton *addButton = new QPushButton("Добавить");
    QPushButton *editButton = new QPushButton("Изменить");
    QPushButton (*deleteButton) = new QPushButton("Удалить");
    QPushButton *refreshButton = new QPushButton("Обновить");

    QHBoxLayout (*buttons) = new QHBoxLayout();

    buttons->addWidget(addButton);
    buttons->addWidget(editButton);
    buttons->addWidget(deleteButton);
    buttons->addWidget(refreshButton);

    layout->addWidget(title);
    layout->addWidget(searchEdit);
    layout->addWidget(table);
    layout->addLayout(buttons);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::addVinyl);
    connect(editButton, &QPushButton::clicked, this, &MainWindow::editVinyl);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteVinyl);
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::updateTable);
    connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::searchVinyls);
}

void MainWindow::updateTable()
{
    QJsonArray records = client.getRecords();
    table->setRowCount(0);

    if (records.isEmpty() &&
        client.send({{"command", "list"}}).isEmpty())
    {
        QMessageBox::warning(this, "Подключение", "Не удалось подключиться к серверу. Запустите сервер.");
        return;
    }

    for (int i = 0; i < records.size(); ++i) {
        QJsonObject record = records[i].toObject();
        int row = table->rowCount();
        table->insertRow(row);

        QTableWidgetItem *artist = new QTableWidgetItem(record["artist"].toString());
        artist->setData(Qt::UserRole, i);
        table->setItem(row, 0, artist);
        table->setItem(row, 1, new QTableWidgetItem(record["album"].toString()));

        table->setItem(row, 2, new QTableWidgetItem(QString::number(record["year"].toInt())));
        table->setItem(row, 3, new QTableWidgetItem(record["genre"].toString()));
        table->setItem(row, 4, new QTableWidgetItem(record["condition"].toString()));
    }

    searchVinyls(searchEdit->text());
}

int MainWindow::getSelectedIndex()
{
    int row = table->currentRow();
    if (row < 0 || !table->item(row, 0))
        return -1;
  
    return table->item(row, 0)->data(Qt::UserRole).toInt();
}

void MainWindow::addVinyl()
{
    VinylDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) 
    {
        if (!client.addRecord(dialog.toJson()))
        {
            QMessageBox::warning(this, "Ошибка", "Не удалось добавить пластинку. Проверьте сервер.");
        }

        updateTable();
    }
}

void MainWindow::editVinyl()
{
    int index = getSelectedIndex();
    if (index < 0) 
    {
        QMessageBox::warning(this, "Ошибка", "Выберите пластинку.");
        return;
    }

    QJsonArray records = client.getRecords();
    if (index >= records.size())
        return;

    VinylDialog dialog(this);
    dialog.setWindowTitle("Изменение пластинки");
    dialog.setRecord(records[index].toObject());

    if (dialog.exec() == QDialog::Accepted) 
    {
        if (!client.editRecord(index, dialog.toJson())) {
            QMessageBox::warning(this, "Ошибка", "Не удалось изменить пластинку.");
        }

        updateTable();
    }
}

void MainWindow::deleteVinyl()
{
    int index = getSelectedIndex();
    if (index < 0) 
    {
        QMessageBox::warning(this, "Ошибка", "Выберите пластинку.");
        return;
    }

    if (QMessageBox::question(this, "Удаление", "Удалить выбранную пластинку?", QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) 
    {
        if (!client.deleteRecord(index)) {
            QMessageBox::warning( this, "Ошибка", "Не удалось удалить пластинку.");
        }

        updateTable();
    }
}

void MainWindow::searchVinyls(const QString &text)
{
    QJsonArray records = client.getRecords();
    QString value = text.trimmed();

    for (int row = 0; row < table->rowCount(); ++row) 
    {
        int index = table->item(row, 0)->data(Qt::UserRole).toInt();
        if (index >= records.size())
            continue;

        QJsonObject record = records[index].toObject();
        bool show = value.isEmpty() || record["artist"].toString().contains(value, Qt::CaseInsensitive) || record["album"].toString().contains(value, Qt::CaseInsensitive);
        table->setRowHidden(row, !show);
    }
}          