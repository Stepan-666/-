#include "vinyl_tests.hpp"
#include "vinyl.hpp"
#include "catalog.hpp"
#include <QtTest>
#include <QJsonObject>
#include <QTemporaryDir>

void VinylTest::initTestCase()
{
}

void VinylTest::init()
{
}

void VinylTest::testVinyl()
{
    Vinyl vinyl;

    QCOMPARE(vinyl.getArtist(), QString(""));
    QCOMPARE(vinyl.getAlbum(), QString(""));
    QCOMPARE(vinyl.getYear(), 2000);
    QCOMPARE(vinyl.getGenre(), QString(""));
    QCOMPARE(vinyl.getCondition(), QString(""));

    Vinyl second("Queen", "A Night at the Opera", 1975,
                "Rock", "Отличное");

    QCOMPARE(second.getArtist(), QString("Queen"));
    QCOMPARE(second.getAlbum(), QString("A Night at the Opera"));
    QCOMPARE(second.getYear(), 1975);
    QCOMPARE(second.getGenre(), QString("Rock"));
    QCOMPARE(second.getCondition(), QString("Отличное"));
}

void VinylTest::testJson()
{
    Vinyl vinyl("Pink Floyd", "The Wall", 1979, "Rock", "Хорошее");

    QJsonObject obj = vinyl.toJson();

    QCOMPARE(obj["artist"].toString(), QString("Pink Floyd"));
    QCOMPARE(obj["album"].toString(), QString("The Wall"));
    QCOMPARE(obj["year"].toInt(), 1979);
    QCOMPARE(obj["genre"].toString(), QString("Rock"));
    QCOMPARE(obj["condition"].toString(), QString("Хорошее"));

    Vinyl newVinyl = Vinyl::fromJson(obj);

    QCOMPARE(newVinyl.getArtist(), vinyl.getArtist());
    QCOMPARE(newVinyl.getAlbum(), vinyl.getAlbum());
    QCOMPARE(newVinyl.getYear(), vinyl.getYear());
    QCOMPARE(newVinyl.getGenre(), vinyl.getGenre());
    QCOMPARE(newVinyl.getCondition(), vinyl.getCondition());
}

void VinylTest::testCatalog()
{
    Catalog catalog;

    QCOMPARE(catalog.count(), 0);

    Vinyl first("Queen", "News of the World", 1977, "Rock", "Хорошее");
    Vinyl second("ABBA", "Arrival", 1976, "Pop", "Отличное");

    catalog.addVinyl(first);
    catalog.addVinyl(second);

    QCOMPARE(catalog.count(), 2);
    QCOMPARE(catalog.getVinyl(0).getArtist(), QString("Queen"));
    QCOMPARE(catalog.getVinyl(1).getAlbum(), QString("Arrival"));

    QVERIFY(catalog.getVinyl(-1).getArtist().isEmpty());
    QVERIFY(catalog.getVinyl(5).getAlbum().isEmpty());

    Vinyl changed("Queen", "Jazz", 1980, "Jazz", "Плохое");
    QVERIFY(catalog.editVinyl(0, changed));
    QCOMPARE(catalog.getVinyl(0).getAlbum(), QString("Jazz"));
    QVERIFY(!catalog.editVinyl(-1, changed));
    QVERIFY(!catalog.editVinyl(10, changed));

    QVector<int> found = catalog.search("queen");
    QCOMPARE(found.size(), 1);
    QCOMPARE(found[0], 0);

    found = catalog.search("Arrival");
    QCOMPARE(found.size(), 1);
    QCOMPARE(found[0], 1);

    found = catalog.search("");
    QCOMPARE(found.size(), 2);

    QVERIFY(catalog.deleteVinyl(1));
    QCOMPARE(catalog.count(), 1);
    QVERIFY(!catalog.deleteVinyl(-1));
    QVERIFY(!catalog.deleteVinyl(5));

    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    QString fileName = dir.path() + "/vinyls.json";
    QVERIFY(catalog.save(fileName));

    Catalog newCatalog;
    QVERIFY(newCatalog.load(fileName));
    QCOMPARE(newCatalog.count(), 1);
    QCOMPARE(newCatalog.getVinyl(0).getArtist(), QString("Queen"));
    QCOMPARE(newCatalog.getVinyl(0).getAlbum(), QString("Jazz"));
}

void VinylTest::cleanup()
{
}

void VinylTest::cleanupTestCase()
{
}