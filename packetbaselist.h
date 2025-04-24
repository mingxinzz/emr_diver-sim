#ifndef PACKETBASELIST_H
#define PACKETBASELIST_H

#include "packetbase.h"
#include <QVector>

class PacketBaseList
{
public:
    PacketBaseList();

    bool insert(int position, PacketBase &packet);
    bool append(PacketBase &packet);

    bool remove(int position, int rows);

    int size() const;

    PacketBase at(int i) const;
private:
    QVector<PacketBase> diverPosList;
};

#endif // PACKETBASELIST_H
