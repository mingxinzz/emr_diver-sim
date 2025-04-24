#ifndef ROVPOSPACKETMODEL_H
#define ROVPOSPACKETMODEL_H

#include "diverpospacketmodel.h"

class RovPosPacketModel : public DiverPosPacketModel
{
public:
    explicit RovPosPacketModel(QObject *parent = nullptr);

    int columnCount(const QModelIndex &parent) const override;

    QVariant data(const QModelIndex &index, int role) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;

    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    Qt::ItemFlags flags(const QModelIndex &index) const override;

private:
    const static int COLUMN_NUM = 10;
    const static QString columnHeaders[COLUMN_NUM];
};

#endif // ROVPOSPACKETMODEL_H
