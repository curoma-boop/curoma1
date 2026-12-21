#include <QCoreApplication>
#include <QDebug>
int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);
    qInfo() << "Qt6 C++ in Docker! Version:" << qVersion() << "| Author: Timur";
    return 0;
}
