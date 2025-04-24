#include "rovpospacketmodel.h"

const QString RovPosPacketModel::columnHeaders[COLUMN_NUM] = {
    QObject::tr(""),
    QObject::tr("编号"),
    QObject::tr("起点经纬度"),
    QObject::tr("起点深度(m)"),
    QObject::tr("起点温度(°C)"),
    QObject::tr("终点经纬度"),
    QObject::tr("终点深度(m)"),
    QObject::tr("终点温度(°C)"),
    QObject::tr("发送次数"),
    QObject::tr("更新频率(ms)")
};

RovPosPacketModel::RovPosPacketModel(QObject *parent)
    : DiverPosPacketModel{parent}
{

}

int RovPosPacketModel::columnCount(const QModelIndex &parent) const
{
    return COLUMN_NUM;
}

QVariant RovPosPacketModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
    {
        return QVariant();
    }

    int column = index.column();
    int row = index.row();

    PacketBase packet = packetList.at(row);

    if (row >= packetList.size())
    {
        return QVariant();
    }

    switch (role)
    {
    case Qt::TextAlignmentRole:
        return QVariant(Qt::AlignCenter);

    case Qt::DisplayRole:
        switch (column)
        {
        case 1:// 编号
            return packet.getId();
            break;
        case 2:// 起点经纬度
            return QString("(%1,%2)").arg(packet.getLongitude()*1.0/PacketBase::BASE_METRIC, 0, 'd', 7)
                .arg(packet.getLatitude()*1.0/PacketBase::BASE_METRIC, 0, 'f', 7);
            break;

        case 3:// 起点深度
            return QString("%1").arg(packet.getDepth()*1.0f/PacketBase::DEPTH_METRIC, 0, 'f', 2);
            break;

        case 4: // 起点温度(°C)
            return QString("%1").arg(packet.getTemperature()*1.0f/PacketBase::TEMPERATURE_METRIC, 0, 'f', 4);
            break;

        case 5:// 终点经纬度
            return QString("(%1,%2)").arg(packet.getLongitude()*1.0/PacketBase::BASE_METRIC, 0, 'f', 7)
                .arg(packet.getLatitude()*1.0/PacketBase::BASE_METRIC, 0, 'f', 7);
            break;

        case 6:// 终点深度
            return QString("%1").arg(packet.getDepth()*1.0f/PacketBase::DEPTH_METRIC, 0, 'f', 2);
            break;

        case 7: // 终点温度(°C)
            return QString("%1").arg(packet.getTemperature()*1.0f/PacketBase::TEMPERATURE_METRIC, 0, 'f', 4);
            break;

        case 8:// 发送次数
            return packet.getTotal();
            break;

        case 9:// 更新频率
            return packet.getInterval();
            break;

        default: // 0 or 10
            return QVariant();
            break;
        }
        break;
        /*
    case Qt::CheckStateRole:
        if (column == 0)
        {
            return item.isSelected() ? Qt::Checked : Qt::Unchecked;
        }
        break;
*/
    default:
        return QVariant();
        break;
    }

    return QVariant();
}

bool RovPosPacketModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid())
    {
        return false;
    }

    int column = index.column();
    int row = index.row();

    PacketBase packet = packetList.at(row);

    switch (role)
    {
    case Qt::DisplayRole:
        break;

        /*
    case Qt::CheckStateRole:
        if (column == 0)
        {
            packet.setSelected(value.toInt() == Qt::Checked);
            packetList.replace(row, item);
        }
        break;
        */
    default:
        return false;
    }

    return true;
}

QVariant RovPosPacketModel::headerData(int section, Qt::Orientation orientation,
                        int role) const
{
    switch (role)
    {
    case Qt::DisplayRole:
        if (orientation == Qt::Horizontal)
        {
            if (section >= 0 && section < COLUMN_NUM)
            {
                return columnHeaders[section];
            }
        }
        break;
    }

    return QVariant();
}

Qt::ItemFlags RovPosPacketModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
    {
        return QAbstractItemModel::flags(index);
    }

    Qt::ItemFlags flags = Qt::ItemIsEnabled | Qt::ItemIsSelectable;
    if (index.column() == 0)
    {
        flags |= Qt::ItemIsUserCheckable;
    }

    return flags;
}
