#ifndef DIVERPOSPACKETLIST_H
#define DIVERPOSPACKETLIST_H

#include "packetbase.h"
#include <QVector>

class DiverPosPacketList
{
public:
    DiverPosPacketList();

    bool insert(int position, PacketBase &packet);
    bool append(PacketBase &packet);

    bool remove(int position, int rows);

    int size() const;

    PacketBase at(int i) const;
private:
    QVector<PacketBase> diverPosList;
};

#endif // DIVERPOSPACKETLIST_H
