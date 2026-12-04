#include "apiclient.hpp"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

ApiClient::ApiClient(QObject *parent) : QObject(parent)
{
}

void ApiClient::searchAlbum(const QString &artist, const QString &album)
{
    QUrl url("https://musicbrainz.org/ws/2/release-group/");
    QUrlQuery query;
    query.addQueryItem("query", QString("artist:\"%1\" AND releasegroup:\"%2\"").arg(artist, album));
    query.addQueryItem("fmt", "json");
    query.addQueryItem("limit", "1");
    url.setQuery(query);

    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "VinylCatalog/1.0 (desktop application)");
    QNetworkReply *reply = manager.get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        if (reply->error() != QNetworkReply::NoError) {
            emit failed(reply->errorString());
            reply->deleteLater();
            return;
        }

        QJsonParseError error;
        QJsonDocument document = QJsonDocument::fromJson(reply->readAll(), &error);
        if (error.error != QJsonParseError::NoError || !document.isObject()) {
            emit failed("Не удалось прочитать ответ MusicBrainz.");
            reply->deleteLater();
            return;
        }

        QJsonArray results = document.object().value("release-groups").toArray();
        if (results.isEmpty()) {
            emit failed("Альбом не найден в MusicBrainz.");
            reply->deleteLater();
            return;
        }

        QString date = results.first().toObject().value("first-release-date").toString();
        bool ok = false;
        int year = date.left(4).toInt(&ok);
        if (ok)
            emit infoFound(year);
        else
            emit failed("Год выпуска отсутствует в ответе MusicBrainz.");

        reply->deleteLater();
    });
}
