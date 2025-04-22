#ifndef PACKETBASETESTER_H
#define PACKETBASETESTER_H

#include "packetbase.h"
#include <QFile>
#include <QDebug>

class PacketBaseTester
{
public:
    PacketBaseTester();

    PacketBase packet;

    bool readFromFile(QString path);
    void encodePacket();
    void decodePacket();

    QByteArray data;
};

#endif // PACKETBASETESTER_H
