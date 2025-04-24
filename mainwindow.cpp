#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    loadMenu = new QMenu(ui->importDiverDataPushButton);
    loadDirAction = new QAction(tr("导入目录"), loadMenu);
    loadFileAction = new QAction(tr("导入文件"), loadMenu);

    loadMenu->addAction(loadDirAction);
    loadMenu->addAction(loadFileAction);

    connect(loadDirAction, &QAction::triggered, this, &MainWindow::loadDiverPosPacketFromDir);
    connect(loadFileAction, &QAction::triggered, this, &MainWindow::loadDiverPosPacketFromFile);

    ui->importDiverDataPushButton->setMenu(loadMenu);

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

void MainWindow::loadDiverPosPacketFromDir()
{
    QString path = QFileDialog::getExistingDirectory(this, tr("选择文件夹"));
    if (diverPosPacketModel->load(path)) {
        statusBar()->showMessage(tr("成功导入蛙人轨迹报文."), 0);
    }
}

void MainWindow::loadDiverPosPacketFromFile()
{
    QStringList fileNames = QFileDialog::getOpenFileNames(this, tr("选择蛙人轨迹文件"), "", "DATs (*.dat)");
    if (diverPosPacketModel->load(fileNames)) {
        statusBar()->showMessage(tr("成功导入蛙人轨迹报文."), 0);
    }
}

void MainWindow::on_saveDiverDataPushButton_clicked()
{
    QString path = QFileDialog::getExistingDirectory(this, tr("保存蛙人轨迹报文"));

    if (diverPosPacketModel->save(path)) {
        statusBar()->showMessage(tr("成功保存蛙人轨迹报文."), 0);
    }
}

