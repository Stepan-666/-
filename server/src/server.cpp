#include "server.hpp"
#include <QTcpSocket>
#include <QJsonArray>
#include <QJsonDocument>
#include <QCoreApplication>

VinylServer::VinylServer(const QString &fileName, QObject *parent): QTcpServer(parent), catalogFile(fileName)
{
    catalog.load(catalogFile);
    listen(QHostAddress::Any, 9999);
    connect(this, &QTcpServer::newConnection, this, &VinylServer::newConnection);
}
QJsonObject VinylServer::processRequest(const QJsonObject &request)
{
    QString command = request["command"].toString();
    QJsonObject answer;
    answer["ok"] = true;
    if (command == "list") 
    {
        QJsonArray array;
        for (int i = 0; i < catalog.count(); ++i)
            array.append(catalog.getVinyl(i).toJson());
        answer["records"] = array;
    } 
    else if (command == "add") 
    {
        catalog.addVinyl(Vinyl::fromJson(request["record"].toObject()));
        answer["ok"] = catalog.save(catalogFile);
    } 
    else if (command == "edit") 
    {
        answer["ok"] = catalog.editVinyl(request["index"].toInt(), Vinyl::fromJson(request["record"].toObject()));
        if (answer["ok"].toBool()) answer["ok"] = catalog.save(catalogFile);
    } 
    else if (command == "delete") 
    {
        answer["ok"] = catalog.deleteVinyl(request["index"].toInt());
        if (answer["ok"].toBool()) answer["ok"] = catalog.save(catalogFile);
    } 
    else if (command == "search") 
    {
        QJsonArray array;
        QVector<int> found = catalog.search(request["text"].toString());
        for (int i = 0; i < found.size(); ++i) array.append(catalog.getVinyl(found[i]).toJson());
        answer["records"] = array;
    } 
    else 
    {
        answer["ok"] = false;
        answer["error"] = "Unknown command";
    }
    return answer;
}
void VinylServer::newConnection()
{
    while (hasPendingConnections()) 
    {
        QTcpSocket *socket = nextPendingConnection();
        connect(socket, &QTcpSocket::readyRead, this, [this, socket]() {
            QByteArray data = socket->readAll();
            QJsonParseError error;
            QJsonDocument doc = QJsonDocument::fromJson(data, &error);
            QJsonObject result;
            if (error.error == QJsonParseError::NoError && doc.isObject()) result = processRequest(doc.object());
            else { result["ok"] = false; result["error"] = "Invalid JSON"; }
            socket->write(QJsonDocument(result).toJson(QJsonDocument::Compact) + "\n");
            socket->flush();
            socket->disconnectFromHost();
        });
        connect(socket, &QTcpSocket::disconnected, socket, &QTcpSocket::deleteLater);
    }
}