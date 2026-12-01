#include <QCoreApplication>
#include <QDir>
#include "server.hpp"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QString file = QCoreApplication::applicationDirPath() + "/catalog.json";
    VinylServer server(file);
    return app.exec();
}