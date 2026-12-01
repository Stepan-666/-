#include "client.hpp"
#include <QTcpSocket>
#include <QJsonDocument>

QJsonObject CatalogClient::send(const QJsonObject &request)
{
    QTcpSocket socket;
    socket.connectToHost("127.0.0.1", 9999);
    if (!socket.waitForConnected(2000)) return QJsonObject();
    socket.write(QJsonDocument(request).toJson(QJsonDocument::Compact) + "\n");
    if (!socket.waitForBytesWritten(2000) || !socket.waitForReadyRead(3000)) return QJsonObject();
    QByteArray data = socket.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    socket.disconnectFromHost();
    return doc.isObject() ? doc.object() : QJsonObject();
}
QJsonArray CatalogClient::getRecords()
{
    return send({{"command", "list"}})["records"].toArray();
}
bool CatalogClient::addRecord(const QJsonObject &record)
{
    return send({{"command", "add"}, {"record", record}})["ok"].toBool();
}
bool CatalogClient::editRecord(int index, const QJsonObject &record)
{
    return send({{"command", "edit"}, {"index", index}, {"record", record}})["ok"].toBool();
}
bool CatalogClient::deleteRecord(int index)
{
    return send({{"command", "delete"}, {"index", index}})["ok"].toBool();
}
QJsonArray CatalogClient::searchRecords(const QString &text)
{
    return send({{"command", "search"}, {"text", text}})["records"].toArray();
}
