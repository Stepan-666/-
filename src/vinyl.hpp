#pragma once
#include <QString>
#include <QJsonObject>

class Vinyl
{
private:
    QString artist;
    QString album;
    int year;
    QString genre;
    QString condition;

public:
    Vinyl();
    Vinyl(const QString &artist, const QString &album, int year,
          const QString &genre, const QString &condition);

    QString getArtist() const;
    QString getAlbum() const;
    int getYear() const;
    QString getGenre() const;
    QString getCondition() const;

    QJsonObject toJson() const;
    static Vinyl fromJson(const QJsonObject &obj);
};