#pragma once
#include <QObject>

class CatalogTest : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    void emptyCatalog();
    void addAndGetVinyl();
    void getInvalidIndex();
    void editVinyl();
    void editInvalidIndex();
    void deleteVinyl();
    void deleteInvalidIndex();
    void searchByArtist();
    void searchByAlbum();
    void searchEmptyAndNotFound();
};