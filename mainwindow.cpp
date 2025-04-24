#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    udpEndPointLabel = new QLabel(tr("UDP服务器信息 : %1:%2\t并发线程数 : %3\t")
                                      .arg(udpServerIp).arg(udpServerPort)
                                      .arg(threadNum));
    statusBar()->addPermanentWidget(udpEndPointLabel);

    loadDiverMenu = new QMenu(ui->importDiverDataPushButton);
    loadDiverDirAction = new QAction(tr("导入目录"), loadDiverMenu);
    loadDiverFileAction = new QAction(tr("导入文件"), loadDiverMenu);

    loadRovMenu = new QMenu(ui->importRovDataPushButton);
    loadRovDirAction = new QAction(tr("导入目录"), loadRovMenu);
    loadRovFileAction = new QAction(tr("导入文件"), loadRovMenu);

    loadDiverMenu->addAction(loadDiverDirAction);
    loadDiverMenu->addAction(loadDiverFileAction);

    loadRovMenu->addAction(loadRovDirAction);
    loadRovMenu->addAction(loadRovFileAction);

    connect(loadDiverDirAction, &QAction::triggered, this, &MainWindow::loadDiverPosPacketFromDir);
    connect(loadDiverFileAction, &QAction::triggered, this, &MainWindow::loadDiverPosPacketFromFile);

    connect(loadRovDirAction, &QAction::triggered, this, &MainWindow::loadRovPosPacketFromDir);
    connect(loadRovFileAction, &QAction::triggered, this, &MainWindow::loadRovPosPacketFromFile);

    ui->importDiverDataPushButton->setMenu(loadDiverMenu);
    ui->importRovDataPushButton->setMenu(loadRovMenu);

    server = new UdpServer(this);
    client = new UdpClient(this);

    server->start();
    client->start();

    initPacketsListTableView();

    QIntValidator *validator = new QIntValidator(this);
    validator->setRange(1, 500);

    QIntValidator *validator2 = new QIntValidator(this);
    validator2->setRange(1, 10);

    ui->lineEditDiverNum->setValidator(validator);
    ui->rovNumLineEdit->setValidator(validator2);

    ui->updateDiverDataPushButton->setEnabled(false);
    ui->updateRovDataPushButton->setEnabled(false);

    networkConfigDialog = new NetworkConfigDialog(this);

    connect(networkConfigDialog, &NetworkConfigDialog::updEndPointChanged,
            this, &MainWindow::setUdpEndPoint);

    settingMenu = new QMenu(tr("设置"));
    traceDockWidgetToggleAction = ui->traceParamDockWidget->toggleViewAction();
    logDockWidgetToggleAction = ui->logDockWidget->toggleViewAction();
    networkConfigAction = new QAction(tr("网络设置"), settingMenu);

    settingMenu->addAction(traceDockWidgetToggleAction);
    settingMenu->addAction(logDockWidgetToggleAction);
    settingMenu->addAction(networkConfigAction);

    connect(networkConfigAction, &QAction::triggered, this, &MainWindow::on_actionNetworkSetting_triggered);
    menuBar()->addMenu(settingMenu);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setUdpEndPoint(QString ip, unsigned int port, unsigned int threadNum)
{
    this->udpServerIp = ip;
    this->udpServerPort = port;
    this->threadNum = threadNum;

    udpEndPointLabel->setText(tr("UDP服务器信息 : %1:%2\t并发线程数 : %3")
                                      .arg(udpServerIp).arg(udpServerPort)
                                      .arg(threadNum));

    statusBar()->showMessage(tr("UDP服务器信息设置成功."), 0);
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

    rovPosPacketModel = new RovPosPacketModel(this);
    // diverPosPacketModel->openFile("./config/packetlist.json");

    ui->rovPosPacketTableView->setModel(rovPosPacketModel);

    ui->rovPosPacketTableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->rovPosPacketTableView->setSelectionBehavior(QAbstractItemView::SelectRows);

    ui->rovPosPacketTableView->setColumnWidth(0, 30);
    ui->rovPosPacketTableView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);

    ui->rovPosPacketTableView->setColumnWidth(1, 60);
    ui->rovPosPacketTableView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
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

void MainWindow::loadRovPosPacketFromDir()
{
    QString path = QFileDialog::getExistingDirectory(this, tr("选择文件夹"));
    if (rovPosPacketModel->load(path)) {
        statusBar()->showMessage(tr("成功导入ROV轨迹报文."), 0);
    }
}

void MainWindow::loadRovPosPacketFromFile()
{
    QStringList fileNames = QFileDialog::getOpenFileNames(this, tr("选择ROV轨迹文件"), "", "DATs (*.dat)");
    if (rovPosPacketModel->load(fileNames)) {
        statusBar()->showMessage(tr("成功导入ROV轨迹报文."), 0);
    }
}

void MainWindow::on_saveDiverDataPushButton_clicked()
{
    QString path = QFileDialog::getExistingDirectory(this, tr("保存蛙人轨迹报文"));

    if (diverPosPacketModel->save(path)) {
        statusBar()->showMessage(tr("成功保存蛙人轨迹报文."), 0);
    }
}

void MainWindow::on_rovNumLineEdit_textChanged(const QString &arg1)
{
    ui->updateRovDataPushButton->setEnabled(!arg1.isEmpty());
}


void MainWindow::on_updateRovDataPushButton_clicked()
{
    int rovNum = ui->rovNumLineEdit->text().toInt();
    int total = ui->rovPacketNumComboBox->currentText().toInt();

    for (int i = 0; i < rovNum; ++i) {
        PacketBase packet;
        packet.setCoordinate((i+1)*PacketBase::BASE_METRIC, (i+1)*PacketBase::BASE_METRIC);
        packet.setDepth((i+1)*PacketBase::DEPTH_METRIC);
        packet.setId(i);
        packet.setTotal(total);

        rovPosPacketModel->appendRow(packet);
    }
}

void MainWindow::on_clearRovDataPushButton_clicked()
{
    rovPosPacketModel->removeAllRows();
}

void MainWindow::on_saveRovDataPushButton_clicked()
{
    QString path = QFileDialog::getExistingDirectory(this, tr("保存Rov轨迹报文"));

    if (rovPosPacketModel->save(path)) {
        statusBar()->showMessage(tr("成功保存Rov轨迹报文."), 0);
    }
}

void MainWindow::on_actionNetworkSetting_triggered()
{
    if (networkConfigDialog == nullptr) {
        networkConfigDialog = new NetworkConfigDialog(this);
    }

    networkConfigDialog->setUdpEndPoint(udpServerIp, udpServerPort, threadNum);
    networkConfigDialog->exec();
}
