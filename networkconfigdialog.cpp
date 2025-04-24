#include "networkconfigdialog.h"
#include "ui_networkconfigdialog.h"

NetworkConfigDialog::NetworkConfigDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::NetworkConfigDialog)
{
    ui->setupUi(this);

    this->setFixedSize(sizeHint());
}

NetworkConfigDialog::~NetworkConfigDialog()
{
    delete ui;
}

void NetworkConfigDialog::setUdpEndPoint(QString ip, unsigned int port, unsigned int threadNum)
{
    this->udpServerIp = ip;
    this->udpServerPort = port;
    this->threadNum = threadNum;

    ui->udpServerIpLineEdit->setText(this->udpServerIp);
    ui->udpServerPortLineEdit->setText(QString::number(this->udpServerPort));
    ui->threadNumLineEdit->setText(QString::number(this->threadNum));
}

void NetworkConfigDialog::on_cancelPushButton_clicked()
{
    reject();
}

void NetworkConfigDialog::on_confirmPushButton_clicked()
{
    bool changed = false;
    if (ui->udpServerIpLineEdit->text() != udpServerIp) {
        changed = true;
        udpServerIp = ui->udpServerIpLineEdit->text();
    }

    if (ui->udpServerPortLineEdit->text().toUInt() != udpServerPort) {
        changed = true;
        udpServerPort = ui->udpServerPortLineEdit->text().toUInt();
    }

    if (ui->threadNumLineEdit->text().toUInt() != threadNum) {
        changed = true;
        threadNum = ui->threadNumLineEdit->text().toUInt();
    }

    if (changed == true) {
        emit updEndPointChanged(udpServerIp, udpServerPort, threadNum);
    }

    accept();
}

