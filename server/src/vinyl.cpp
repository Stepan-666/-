#include "vinyl.hpp"

Vinyl::Vinyl()
{
    artist = "";
    album = "";
    year = 2000;
    genre = "";
    condition = "";
}

Vinyl::Vinyl(const QString &artist, const QString &album, int year, const QString &genre, const QString &condition)
{
    this->artist = artist;
    this->album = album;
    this->year = year;
    this->genre = genre;
    this->condition = condition;
}

QString Vinyl::getArtist() const
{
    return artist;
}

QString Vinyl::getAlbum() const
{
    return album;
}

int Vinyl::getYear() const
{
    return year;
}

QString Vinyl::getGenre() const
{
    return genre;
}

QString Vinyl::getCondition() const
{
    return condition;
}

QJsonObject Vinyl::toJson() const
{
    QJsonObject obj;
    obj["artist"] = artist;
    obj["album"] = album;
    obj["year"] = year;
    obj["genre"] = genre;
    obj["condition"] = condition;
    return obj;
}

Vinyl Vinyl::fromJson(const QJsonObject &obj)
{
    return Vinyl(
        obj["artist"].toString(),
        obj["album"].toString(),
        obj["year"].toInt(),
        obj["genre"].toString(),
        obj["condition"].toString()
    );
}