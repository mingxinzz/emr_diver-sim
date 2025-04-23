#include "mainwindow.h"

#include <QApplication>
#include "packetbasetester.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    PacketBaseTester tester;
    tester.readFromFile("./1.dat");

    tester.encodePacket();

    tester.decodePacket();
    tester.sendPacket();

    return a.exec();
}
