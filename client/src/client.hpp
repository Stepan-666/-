#pragma once
#include <QJsonObject>
#include <QJsonArray>
class CatalogClient
{
public:
    QJsonObject send(const QJsonObject &request);
    QJsonArray getRecords();
    bool addRecord(const QJsonObject &record);
    bool editRecord(int index, const QJsonObject &record);
    bool deleteRecord(int index);
    QJsonArray searchRecords(const QString &text);
};