#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <atomic>
#include <thread>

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

    int sockFd = -1;
    std::atomic<bool> socketRunning{false};
    std::thread recvThread;

    void stopSocket();
    void resetUiDisconnected();
};

#endif