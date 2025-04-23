#ifndef DIVERPOSPACKETMODEL_H
#define DIVERPOSPACKETMODEL_H

#include "diverpospacketlist.h"
#include <QAbstractTableModel>

class DiverPosPacketModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit DiverPosPacketModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent) const override;
    int columnCount(const QModelIndex &parent) const override;

    QVariant data(const QModelIndex &index, int role) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;

    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    Qt::ItemFlags flags(const QModelIndex &index) const override;

    bool openFile(QString filePath);

    bool removeRows(int position, int rows, const QModelIndex &parent) override;
    bool insertRows(int position, int rows, const QModelIndex &parent) override;
    bool appendRow(PacketBase &packet);

    bool removeAllRows();

    bool saveFile(QString filePath = nullptr);

private:
    DiverPosPacketList packetList;
    PacketBase tempPacket;

    const static int COLUMN_NUM = 8;
    const static QString columnHeaders[COLUMN_NUM];

    QString filePath;
};

#endif // DIVERPOSPACKETMODEL_H
