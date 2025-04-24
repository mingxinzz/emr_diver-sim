#include "mainwindow.h"

#include <QApplication>
#include "packetbasetester.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;

    QFile styleFile(":/qss/style.qss");

    if (styleFile.open(QIODevice::ReadOnly))
    {
        QString style = styleFile.readAll();
        w.setStyleSheet(style);
    }
    else
    {
        qDebug() << "Failed to load style.qss file";
    }

    w.show();

    PacketBaseTester tester;
    tester.readFromFile("./1.dat");

    tester.encodePacket();

    tester.decodePacket();
    tester.sendPacket();

    return a.exec();
}
