#ifndef NETWORKCONFIGDIALOG_H
#define NETWORKCONFIGDIALOG_H

#include <QDialog>

namespace Ui {
class NetworkConfigDialog;
}

class NetworkConfigDialog : public QDialog
{
    Q_OBJECT

public:
    explicit NetworkConfigDialog(QWidget *parent = nullptr);
    ~NetworkConfigDialog();

    void setUdpEndPoint(QString ip, unsigned int port, unsigned int threadNum = 1);

signals:
    void updEndPointChanged(QString ip, unsigned int port, unsigned int threadNum);

private slots:
    void on_cancelPushButton_clicked();

    void on_confirmPushButton_clicked();

private:
    Ui::NetworkConfigDialog *ui;

    QString udpServerIp;
    unsigned int udpServerPort;
    unsigned int threadNum;
};

#endif // NETWORKCONFIGDIALOG_H
