#pragma once
#include <QObject>

class JsonTest : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    void vinylToJson();
    void vinylFromJson();
    void vinylFromIncompleteJson();
    void catalogSaveAndLoad();
    void catalogLoadMissingFile();
    void catalogLoadInvalidJson();
    void catalogLoadNotArray();
    void catalogLoadArrayWithWrongElement();
    void catalogSaveInvalidPath();
};