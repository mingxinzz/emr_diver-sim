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
}

MainWindow::~MainWindow()
{
    delete ui;
}
