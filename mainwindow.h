#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFileDialog>
#include <QLabel>

#include "udpclient.h"
#include "udpserver.h"
#include "diverpospacketmodel.h"
#include "rovpospacketmodel.h"

#include "networkconfigdialog.h"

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

public slots:
    void setUdpEndPoint(QString ip, unsigned int port, unsigned int threadNum);

private slots:
    void on_ClearDiverDataPushButton_clicked();

    void on_lineEditDiverNum_textChanged(const QString &arg1);

    void on_updateDiverDataPushButton_clicked();

    void loadDiverPosPacketFromDir();
    void loadDiverPosPacketFromFile();

    void loadRovPosPacketFromDir();
    void loadRovPosPacketFromFile();

    void on_saveDiverDataPushButton_clicked();

    void on_rovNumLineEdit_textChanged(const QString &arg1);

    void on_updateRovDataPushButton_clicked();

    void on_clearRovDataPushButton_clicked();

    void on_saveRovDataPushButton_clicked();

    void on_actionNetworkSetting_triggered();

private:
    void initPacketsListTableView();

    QString udpServerIp = "127.0.0.1";
    unsigned int udpServerPort = 1122;
    unsigned int threadNum = 1;

    Ui::MainWindow *ui;

    QLabel *udpEndPointLabel;

    QMenu *loadDiverMenu;
    QAction *loadDiverDirAction;
    QAction *loadDiverFileAction;

    QMenu *loadRovMenu;
    QAction *loadRovDirAction;
    QAction *loadRovFileAction;

    QMenu *settingMenu;
    QAction *traceDockWidgetToggleAction;
    QAction *logDockWidgetToggleAction;
    QAction *networkConfigAction;

    UdpServer *server;
    UdpClient *client;

    DiverPosPacketModel *diverPosPacketModel = nullptr;
    RovPosPacketModel *rovPosPacketModel = nullptr;

    NetworkConfigDialog *networkConfigDialog = nullptr;
};
#endif // MAINWINDOW_H
