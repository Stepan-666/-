#include "test_vinyl.hpp"
#include "vinyl.hpp"
#include <QTest>

void VinylTest::initTestCase() {}
void VinylTest::cleanupTestCase() {}
void VinylTest::init() {}
void VinylTest::cleanup() {}

void VinylTest::defaultConstructor()
{
    Vinyl vinyl;
    QCOMPARE(vinyl.getArtist(), QString());
    QCOMPARE(vinyl.getAlbum(), QString());
    QCOMPARE(vinyl.getYear(), 2000);
    QCOMPARE(vinyl.getGenre(), QString());
    QCOMPARE(vinyl.getCondition(), QString());
}

void VinylTest::parameterizedConstructor()
{
    Vinyl vinyl("Queen", "A Night at the Opera", 1975, "Rock", "Отличное");
    QCOMPARE(vinyl.getArtist(), QString("Queen"));
    QCOMPARE(vinyl.getAlbum(), QString("A Night at the Opera"));
    QCOMPARE(vinyl.getYear(), 1975);
    QCOMPARE(vinyl.getGenre(), QString("Rock"));
    QCOMPARE(vinyl.getCondition(), QString("Отличное"));
}

void VinylTest::getters()
{
    Vinyl vinyl("ABBA", "Arrival", 1976, "Pop", "Хорошее");
    QCOMPARE(vinyl.getArtist(), QString("ABBA"));
    QCOMPARE(vinyl.getAlbum(), QString("Arrival"));
    QCOMPARE(vinyl.getYear(), 1976);
    QCOMPARE(vinyl.getGenre(), QString("Pop"));
    QCOMPARE(vinyl.getCondition(), QString("Хорошее"));
}