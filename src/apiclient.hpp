#pragma once
#include <QObject>
#include <QString>
#include <QNetworkAccessManager>

class ApiClient : public QObject
{
    Q_OBJECT
public:
    explicit ApiClient(QObject *parent = nullptr);
    void searchAlbum(const QString &artist, const QString &album);

signals:
    void failed(const QString &message);
    void infoFound(int year);

private:
    QNetworkAccessManager manager;
};