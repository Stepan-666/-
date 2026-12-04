#pragma once
#include <QObject>

class VinylTest : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    void defaultConstructor();
    void parameterizedConstructor();
    void getters();
};
