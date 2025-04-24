#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFileDialog>

#include "udpclient.h"
#include "udpserver.h"
#include "diverpospacketmodel.h"
#include "rovpospacketmodel.h"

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

    void loadRovPosPacketFromDir();
    void loadRovPosPacketFromFile();

    void on_saveDiverDataPushButton_clicked();

    void on_rovNumLineEdit_textChanged(const QString &arg1);

    void on_updateRovDataPushButton_clicked();

    void on_clearRovDataPushButton_clicked();

    void on_saveRovDataPushButton_clicked();

private:
    void initPacketsListTableView();

    Ui::MainWindow *ui;

    QMenu *loadDiverMenu;
    QAction *loadDiverDirAction;
    QAction *loadDiverFileAction;

    QMenu *loadRovMenu;
    QAction *loadRovDirAction;
    QAction *loadRovFileAction;

    UdpServer *server;
    UdpClient *client;

    DiverPosPacketModel *diverPosPacketModel;
    RovPosPacketModel *rovPosPacketModel;

};
#endif // MAINWINDOW_H
