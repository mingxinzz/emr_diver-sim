#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFileDialog>

#include "udpclient.h"
#include "udpserver.h"
#include "diverpospacketmodel.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_ClearDiverDataPushButton_clicked();

    void on_lineEditDiverNum_textChanged(const QString &arg1);

    void on_updateDiverDataPushButton_clicked();

    void loadDiverPosPacketFromDir();
    void loadDiverPosPacketFromFile();

    void on_saveDiverDataPushButton_clicked();

private:
    void initPacketsListTableView();

    Ui::MainWindow *ui;

    QMenu *loadMenu;
    QAction *loadDirAction;
    QAction *loadFileAction;

    UdpServer *server;
    UdpClient *client;

    DiverPosPacketModel *diverPosPacketModel;

};
#endif // MAINWINDOW_H
