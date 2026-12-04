#include "test_catalog.hpp"
#include "catalog.hpp"
#include <QTest>

void CatalogTest::initTestCase() {}
void CatalogTest::cleanupTestCase() {}
void CatalogTest::init() {}
void CatalogTest::cleanup() {}

void CatalogTest::emptyCatalog()
{
    Catalog catalog;
    QCOMPARE(catalog.count(), 0);
}

void CatalogTest::addAndGetVinyl()
{
    Catalog catalog;
    catalog.addVinyl(Vinyl("Queen", "Jazz", 1978, "Rock", "Хорошее"));
    QCOMPARE(catalog.count(), 1);
    QCOMPARE(catalog.getVinyl(0).getArtist(), QString("Queen"));
    QCOMPARE(catalog.getVinyl(0).getAlbum(), QString("Jazz"));
}

void CatalogTest::getInvalidIndex()
{
    Catalog catalog;
    catalog.addVinyl(Vinyl("Queen", "Jazz", 1978, "Rock", "Хорошее"));
    QVERIFY(catalog.getVinyl(-1).getArtist().isEmpty());
    QVERIFY(catalog.getVinyl(1).getAlbum().isEmpty());
}

void CatalogTest::editVinyl()
{
    Catalog catalog;
    catalog.addVinyl(Vinyl("Queen", "Jazz", 1978, "Rock", "Хорошее"));
    Vinyl changed("ABBA", "Arrival", 1976, "Pop", "Отличное");
    QVERIFY(catalog.editVinyl(0, changed));
    QCOMPARE(catalog.getVinyl(0).getArtist(), QString("ABBA"));
    QCOMPARE(catalog.getVinyl(0).getAlbum(), QString("Arrival"));
}

void CatalogTest::editInvalidIndex()
{
    Catalog catalog;
    Vinyl vinyl("ABBA", "Arrival", 1976, "Pop", "Отличное");
    QVERIFY(!catalog.editVinyl(-1, vinyl));
    QVERIFY(!catalog.editVinyl(0, vinyl));
}

void CatalogTest::deleteVinyl()
{
    Catalog catalog;
    catalog.addVinyl(Vinyl("Queen", "Jazz", 1978, "Rock", "Хорошее"));
    QVERIFY(catalog.deleteVinyl(0));
    QCOMPARE(catalog.count(), 0);
}

void CatalogTest::deleteInvalidIndex()
{
    Catalog catalog;
    QVERIFY(!catalog.deleteVinyl(-1));
    QVERIFY(!catalog.deleteVinyl(0));
}

void CatalogTest::searchByArtist()
{
    Catalog catalog;
    catalog.addVinyl(Vinyl("Queen", "Jazz", 1978, "Rock", "Хорошее"));
    catalog.addVinyl(Vinyl("ABBA", "Arrival", 1976, "Pop", "Отличное"));
    QVector<int> result = catalog.search("queen");
    QCOMPARE(result.size(), 1);
    QCOMPARE(result[0], 0);
}

void CatalogTest::searchByAlbum()
{
    Catalog catalog;
    catalog.addVinyl(Vinyl("Queen", "Jazz", 1978, "Rock", "Хорошее"));
    catalog.addVinyl(Vinyl("ABBA", "Arrival", 1976, "Pop", "Отличное"));
    QVector<int> result = catalog.search("ARRIVAL");
    QCOMPARE(result.size(), 1);
    QCOMPARE(result[0], 1);
}

void CatalogTest::searchEmptyAndNotFound()
{
    Catalog catalog;
    catalog.addVinyl(Vinyl("Queen", "Jazz", 1978, "Rock", "Хорошее"));
    catalog.addVinyl(Vinyl("ABBA", "Arrival", 1976, "Pop", "Отличное"));
    QCOMPARE(catalog.search("").size(), 2);
    QCOMPARE(catalog.search("not found").size(), 0);
    QCOMPARE(catalog.search("  Queen  ").size(), 1);
}
