#include "catalog.hpp"
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>

int Catalog::count() const
{
    return vinyls.size();
}

Vinyl Catalog::getVinyl(int index) const
{
    if (index < 0 || index >= vinyls.size())
    {
        return Vinyl();
    }
    return vinyls[index];
}

void Catalog::addVinyl(const Vinyl &vinyl)
{
    vinyls.append(vinyl);
}

bool Catalog::editVinyl(int index, const Vinyl &vinyl)
{
    if (index < 0 || index >= vinyls.size())
    {
        return false;
    }
    vinyls[index] = vinyl;
    return true;
}

bool Catalog::deleteVinyl(int index)
{
    if (index < 0 || index >= vinyls.size())
    {
        return false;
    }
    vinyls.removeAt(index);
    return true;
}

QVector<int> Catalog::search(const QString &text) const
{
    QVector<int> result;
    QString value = text.trimmed();
    for (int i = 0; i < vinyls.size(); i++)
    {
        if (value.isEmpty() || vinyls[i].getArtist().contains(value, Qt::CaseInsensitive) ||
            vinyls[i].getAlbum().contains(value, Qt::CaseInsensitive))
        {
            result.append(i);
        }
    }
    return result;
}

bool Catalog::save(const QString &fileName) const
{
    QJsonArray array;
    for (int i = 0; i < vinyls.size(); i++)
    {
        array.append(vinyls[i].toJson());
    }

    QJsonDocument document(array);
    QSaveFile file(fileName);

    if (!file.open(QIODevice::WriteOnly))
    {
        return false;
    }
    file.write(document.toJson());
    return file.commit();
}

bool Catalog::load(const QString &fileName)
{
    QFile file(fileName);

    if (!file.exists())
    {
        vinyls.clear();
        return true;
    }

    if (!file.open(QIODevice::ReadOnly))
    {
        return false;
    }

    QJsonParseError error;
    QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &error);
    file.close();

    if (error.error != QJsonParseError::NoError || !document.isArray())
    {
        return false;
    }

    QVector<Vinyl> newVinyls;
    QJsonArray array = document.array();
    for (int i = 0; i < array.size(); i++)
    {
        if (!array[i].isObject())
        {
            return false;
        }
        newVinyls.append(Vinyl::fromJson(array[i].toObject()));
    }
    vinyls = newVinyls;
    return true;
}