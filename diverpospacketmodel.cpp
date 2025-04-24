#include "diverpospacketmodel.h"

const QString DiverPosPacketModel::columnHeaders[COLUMN_NUM] = {
      QObject::tr(""),
      QObject::tr("编号"),
      QObject::tr("起点经纬度"),
      QObject::tr("起点深度(米)"),
      QObject::tr("终点经纬度"),
      QObject::tr("终点深度(米)"),
      QObject::tr("发送次数"),
      QObject::tr("更新频率(ms)")
};

DiverPosPacketModel::DiverPosPacketModel(QObject *parent)
    : QAbstractTableModel{parent}
{
}

int DiverPosPacketModel::rowCount(const QModelIndex &parent) const
{
    return packetList.size();
}

int DiverPosPacketModel::columnCount(const QModelIndex &parent) const
{
    return COLUMN_NUM;
}

QVariant DiverPosPacketModel::data(const QModelIndex &index, int role) const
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
        case 4:// 终点经纬度
            return QString("(%1,%2)").arg(packet.getLongitude()*1.0/PacketBase::BASE_METRIC, 0, 'f', 7)
                .arg(packet.getLatitude()*1.0/PacketBase::BASE_METRIC, 0, 'f', 7);
            break;
        case 5:// 终点深度
            return QString("%1").arg(packet.getDepth()*1.0f/PacketBase::DEPTH_METRIC, 0, 'f', 2);
            break;
        case 6:// 发送次数
            return packet.getTotal();
            break;
        case 7:// 更新频率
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

bool DiverPosPacketModel::setData(const QModelIndex &index, const QVariant &value, int role)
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

QVariant DiverPosPacketModel::headerData(int section, Qt::Orientation orientation,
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

Qt::ItemFlags DiverPosPacketModel::flags(const QModelIndex &index) const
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

bool DiverPosPacketModel::load(QString path)
{
    QDir dir(path);
    QStringList filter;
    filter.append("*.dat");

    QStringList fileNames = dir.entryList(filter, QDir::Files);

    for (int i = 0; i < fileNames.length(); ++i) {
        fileNames[i] = path + QDir::separator() + fileNames[i];
    }

    return load(fileNames);
}

bool DiverPosPacketModel::load(QStringList fileNames)
{
    QString fileName;

    qDebug() << "Load packets from: " << fileNames;

    foreach(fileName, fileNames) {
        if (QFileInfo::exists(fileName)) {
            readFromFile(fileName);
        }
    }

    return true;
}

bool DiverPosPacketModel::readFromFile(QString path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }

    QByteArray data = file.readAll();

    PacketBase packet;
    packet.decode(data);
    appendRow(packet);

    return true;
}

bool DiverPosPacketModel::writeToFile(QString path)
{
    QString filePrefix = "Diver-";
    QString fileSuffix = ".dat";


    for(int i = 0; i < packetList.size(); ++i) {
        PacketBase packet = packetList.at(i);
        packet.encode();

        QDateTime currentDateTime = QDateTime::currentDateTime();
        // QString timestamp = currentDateTime.toString("-yyyyMMddhhmmsszzz");
        // QString fileName = filePrefix + packet.toHexString() + timestamp + fileSuffix;
        QString fileName = filePrefix + packet.toHexString() + QString("-%1").arg(i) + fileSuffix;

        fileName = path + QDir::separator() + fileName;

        QFile file(fileName);
        if (!file.open(QIODevice::ReadWrite)) {
            continue;
        }

        file.write(packet.getRawData());
        file.close();
    }


    return true;

}

bool DiverPosPacketModel::save(QString dir)
{
    return writeToFile(dir);
}

bool DiverPosPacketModel::removeRows(int position, int rows, const QModelIndex &parent)
{
    /*
    if (!parent.isValid())
    {
        return false;
    }
    */

    beginRemoveRows(parent, position, position + rows - 1);
    const bool success = packetList.remove(position, rows);
    endRemoveRows();

    return success;
}

bool DiverPosPacketModel::insertRows(int position, int rows, const QModelIndex &parent)
{
    beginInsertRows(parent, position, position + rows - 1);
    const bool success = packetList.append(tempPacket);
    endInsertRows();

    return success;

}

bool DiverPosPacketModel::appendRow(PacketBase &packet)
{
    tempPacket = packet;
    int row = packetList.size();
    return insertRow(row);
}

bool DiverPosPacketModel::removeAllRows()
{
    return removeRows(0, packetList.size(), QModelIndex());
}

