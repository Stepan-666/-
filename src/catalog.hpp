#pragma once
#include <QVector>
#include <QString>
#include "vinyl.hpp"

class Catalog
{
private:
    QVector<Vinyl> vinyls;
public:
    int count() const;
    Vinyl getVinyl(int index) const;
    void addVinyl(const Vinyl &vinyl);
    bool editVinyl(int index, const Vinyl &vinyl);
    bool deleteVinyl(int index);
    QVector<int> search(const QString &text) const;
    bool save(const QString &fileName) const;
    bool load(const QString &fileName);
};