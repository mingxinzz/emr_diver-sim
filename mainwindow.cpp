#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    server = new UdpServer(this);
    client = new UdpClient(this);

    server->start();
    client->start();

    initPacketsListTableView();

    QIntValidator *validator = new QIntValidator(this);
    validator->setRange(1, 500);

    ui->lineEditDiverNum->setValidator(validator);
    ui->updateDiverDataPushButton->setEnabled(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initPacketsListTableView()
{

    diverPosPacketModel = new DiverPosPacketModel(this);
    // diverPosPacketModel->openFile("./config/packetlist.json");

    ui->diverPosPacketTableView->setModel(diverPosPacketModel);

    ui->diverPosPacketTableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->diverPosPacketTableView->setSelectionBehavior(QAbstractItemView::SelectRows);

    ui->diverPosPacketTableView->setColumnWidth(0, 30);
    ui->diverPosPacketTableView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);

    ui->diverPosPacketTableView->setColumnWidth(1, 60);
    ui->diverPosPacketTableView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);

}

void MainWindow::on_ClearDiverDataPushButton_clicked()
{
    diverPosPacketModel->removeAllRows();
}

void MainWindow::on_lineEditDiverNum_textChanged(const QString &arg1)
{
    ui->updateDiverDataPushButton->setEnabled(!arg1.isEmpty());
}


void MainWindow::on_updateDiverDataPushButton_clicked()
{
    int diverNum = ui->lineEditDiverNum->text().toInt();
    int total = ui->packetNumComboBox->currentText().toInt();

    for (int i = 0; i < diverNum; ++i) {
        PacketBase packet;
        packet.setCoordinate((i+1)*PacketBase::BASE_METRIC, (i+1)*PacketBase::BASE_METRIC);
        packet.setDepth((i+1)*PacketBase::DEPTH_METRIC);
        packet.setId(i);
        packet.setTotal(total);

        diverPosPacketModel->appendRow(packet);
    }
}

