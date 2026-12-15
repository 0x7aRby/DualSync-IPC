#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <atomic>
#include <thread>
#include <semaphore.h>
#include "../system-b-shm/shm_common.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QLineEdit;
class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    QLineEdit *usernameInput;
    QLineEdit *serverIpInput;
    QPushButton *connectButton;
    QPushButton *disconnectButton;

    // Socket state (System A)
    int sockFd = -1;
    std::atomic<bool> socketRunning{false};
    std::thread recvThread;

    // Shared Memory state (System B)
    int shmFd = -1;
    ChatMemory *shmPtr = nullptr;
    sem_t *shmSem = nullptr;
    std::atomic<bool> shmRunning{false};
    std::thread shmThread;

    void stopSocket();
    void stopSharedMemory();
    void resetUiDisconnected();
    void appendIncomingMessage(const QString &incoming);
};

#endif