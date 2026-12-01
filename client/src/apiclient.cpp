#include "apiclient.hpp"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>

ApiClient::ApiClient(QObject* parent) : QObject(parent) {}

void ApiClient::searchAlbum(const QString& artist, const QString& album)
{
    QUrl url("https://itunes.apple.com/search");
    QUrlQuery query;
    query.addQueryItem("term", QString("%1 %2").arg(artist, album));
    query.addQueryItem("entity", "album");
    query.addQueryItem("limit", "1");
    url.setQuery(query);

    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "VinylCatalog/1.0");

    QNetworkReply* reply = manager.get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        if (reply->error() != QNetworkReply::NoError) { 
            emit failed(reply->errorString()); 
            reply->deleteLater(); 
            return; 
        }

        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        QJsonArray results = doc.object()["results"].toArray();
        
        if (results.isEmpty()) { 
            emit failed("Альбом не найден в базе iTunes"); 
            reply->deleteLater(); 
            return; 
        }
        
        QJsonObject firstResult = results.first().toObject();
        QString date = firstResult["releaseDate"].toString();
        bool ok = false;
        int year = date.left(4).toInt(&ok); 
        QString genre = firstResult["primaryGenreName"].toString();
        if (ok) {
            emit infoFound(year, genre); 
        } 
        else {
            emit failed("Год выпуска не найден в ответе API");
        }
        
        reply->deleteLater();
    });
}