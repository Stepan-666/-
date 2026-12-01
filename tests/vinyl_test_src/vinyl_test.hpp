#pragma once
#include <QObject>

class VinylTest : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void init();
    void testVinyl();
    void testJson();
    void testCatalog();
    void cleanup();
    void cleanupTestCase();
};
