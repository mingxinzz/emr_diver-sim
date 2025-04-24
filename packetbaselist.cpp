#include "packetbaselist.h"

PacketBaseList::PacketBaseList()
{
    PacketBase packet;
    packet.setCoordinate(1231234567, 341234567);
    packet.setDepth(20099);
    packet.encode();

    append(packet);
}

bool PacketBaseList::insert(int position, PacketBase &packet)
{
    if (position < 0 && position > diverPosList.size())
    {
        return false;
    }

    diverPosList.insert(position, packet);

    return true;
}

bool PacketBaseList::append(PacketBase &packet)
{
    diverPosList.append(packet);
    return true;
}

bool PacketBaseList::remove(int position, int rows)
{
    if (position < 0 || position + rows > diverPosList.size())
    {
        return false;
    }
    diverPosList.remove(position, rows);
    return true;

}

int PacketBaseList::size() const
{
    return diverPosList.size();
}

PacketBase PacketBaseList::at(int i) const
{
    if (i < 0 || i > diverPosList.size())
    {
        return PacketBase();
    }

    return diverPosList.at(i);
}
