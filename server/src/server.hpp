#pragma once
#include <QTcpServer>
#include <QJsonObject>
#include "catalog.hpp"

class VinylServer : public QTcpServer
{
    Q_OBJECT
private:
    Catalog catalog;
    QString catalogFile;
    QJsonObject processRequest(const QJsonObject &request);
private slots:
    void newConnection();
public:
    explicit VinylServer(const QString &fileName, QObject *parent = nullptr);
};