#include "test_json.hpp"
#include "vinyl.hpp"
#include "catalog.hpp"
#include <QTest>
#include <QTemporaryDir>
#include <QFile>
#include <QJsonObject>

void JsonTest::initTestCase() {}
void JsonTest::cleanupTestCase() {}
void JsonTest::init() {}
void JsonTest::cleanup() {}

void JsonTest::vinylToJson()
{
    Vinyl vinyl("Pink Floyd", "The Wall", 1979, "Rock", "Хорошее");
    QJsonObject object = vinyl.toJson();
    QCOMPARE(object.value("artist").toString(), QString("Pink Floyd"));
    QCOMPARE(object.value("album").toString(), QString("The Wall"));
    QCOMPARE(object.value("year").toInt(), 1979);
    QCOMPARE(object.value("genre").toString(), QString("Rock"));
    QCOMPARE(object.value("condition").toString(), QString("Хорошее"));
}

void JsonTest::vinylFromJson()
{
    QJsonObject object;
    object["artist"] = "Pink Floyd";
    object["album"] = "The Wall";
    object["year"] = 1979;
    object["genre"] = "Rock";
    object["condition"] = "Хорошее";
    Vinyl vinyl = Vinyl::fromJson(object);
    QCOMPARE(vinyl.getArtist(), QString("Pink Floyd"));
    QCOMPARE(vinyl.getAlbum(), QString("The Wall"));
    QCOMPARE(vinyl.getYear(), 1979);
    QCOMPARE(vinyl.getGenre(), QString("Rock"));
    QCOMPARE(vinyl.getCondition(), QString("Хорошее"));
}

void JsonTest::vinylFromIncompleteJson()
{
    QJsonObject object;
    object["artist"] = "Queen";
    Vinyl vinyl = Vinyl::fromJson(object);
    QCOMPARE(vinyl.getArtist(), QString("Queen"));
    QCOMPARE(vinyl.getAlbum(), QString());
    QCOMPARE(vinyl.getYear(), 0);
}

void JsonTest::catalogSaveAndLoad()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    QString fileName = directory.path() + "/catalog.json";
    Catalog catalog;
    catalog.addVinyl(Vinyl("Queen", "News of the World", 1977, "Rock", "Хорошее"));
    catalog.addVinyl(Vinyl("ABBA", "Arrival", 1976, "Pop", "Отличное"));
    QVERIFY(catalog.save(fileName));
    Catalog loaded;
    QVERIFY(loaded.load(fileName));
    QCOMPARE(loaded.count(), 2);
    QCOMPARE(loaded.getVinyl(0).getAlbum(), QString("News of the World"));
    QCOMPARE(loaded.getVinyl(1).getArtist(), QString("ABBA"));
}

void JsonTest::catalogLoadMissingFile()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    Catalog catalog;
    catalog.addVinyl(Vinyl("Queen", "Jazz", 1978, "Rock", "Хорошее"));
    QVERIFY(catalog.load(directory.path() + "/missing.json"));
    QCOMPARE(catalog.count(), 0);
}

void JsonTest::catalogLoadInvalidJson()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    QString fileName = directory.path() + "/broken.json";
    QFile file(fileName);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("not json");
    file.close();
    Catalog catalog;
    QVERIFY(!catalog.load(fileName));
}

void JsonTest::catalogLoadNotArray()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    QString fileName = directory.path() + "/object.json";
    QFile file(fileName);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("{\"artist\":\"Queen\"}");
    file.close();
    Catalog catalog;
    QVERIFY(!catalog.load(fileName));
}

void JsonTest::catalogLoadArrayWithWrongElement()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    QString fileName = directory.path() + "/wrong_item.json";
    QFile file(fileName);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("[1]");
    file.close();
    Catalog catalog;
    QVERIFY(!catalog.load(fileName));
}

void JsonTest::catalogSaveInvalidPath()
{
    Catalog catalog;
    catalog.addVinyl(Vinyl("Queen", "Jazz", 1978, "Rock", "Хорошее"));
    QVERIFY(!catalog.save("/this/path/does/not/exist/catalog.json"));
}
