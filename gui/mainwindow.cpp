#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDateTime>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QMetaObject>
#include <QWidget>
#include <QStringList>

#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("OS Chat System");
    resize(800, 600);

    ui->communicationModeComboBox->clear();
    ui->communicationModeComboBox->addItems(
        QStringList() << "Socket" << "Shared Memory"
    );

    ui->chatDisplay->setReadOnly(true);
    ui->chatDisplay->setPlaceholderText("Your conversation will appear here...");

    ui->titleLabel->setText("OS Chat System");
    ui->modeLabel->setText("Communication Method");
    ui->connectionStatusLabel->setText("Disconnected");

    ui->sendButton->setText("Send");
    ui->sendButton->setCursor(Qt::PointingHandCursor);
    ui->messageInput->setPlaceholderText("Type your message here...");

    QWidget *central = ui->centralwidget;

    ui->titleLabel->setGeometry(20, 15, 400, 40);
    ui->modeLabel->setGeometry(20, 65, 150, 30);
    ui->communicationModeComboBox->setGeometry(180, 65, 180, 32);
    ui->connectionStatusLabel->setGeometry(600, 65, 180, 30);

    usernameInput = new QLineEdit(central);
    usernameInput->setObjectName("usernameInput");
    usernameInput->setGeometry(20, 110, 250, 35);
    usernameInput->setPlaceholderText("Enter your username");

    // خانة IP السيرفر (تستخدم في وضع Socket فقط)
    serverIpInput = new QLineEdit(central);
    serverIpInput->setObjectName("serverIpInput");
    serverIpInput->setGeometry(285, 110, 270, 35);
    serverIpInput->setPlaceholderText("Server IP (default: 127.0.0.1)");
    serverIpInput->setText("127.0.0.1");

    connectButton = new QPushButton("Connect", central);
    connectButton->setObjectName("connectButton");
    connectButton->setGeometry(570, 110, 100, 35);

    disconnectButton = new QPushButton("Disconnect", central);
    disconnectButton->setObjectName("disconnectButton");
    disconnectButton->setGeometry(680, 110, 100, 35);

    ui->chatDisplay->setGeometry(20, 160, 760, 310);
    ui->messageInput->setGeometry(20, 490, 600, 42);
    ui->sendButton->setGeometry(640, 490, 140, 42);

    disconnectButton->setEnabled(false);

    setStyleSheet(R"(
        QMainWindow, QWidget#centralwidget { background-color: #F1F5F9; }
        QLabel { color: #334155; font-size: 13px; }
        QLabel#titleLabel { color: #172554; font-size: 26px; font-weight: bold; }
        QLabel#connectionStatusLabel { color: #DC2626; font-size: 13px; font-weight: bold; }
        QLabel#modeLabel { color: #334155; font-size: 13px; font-weight: bold; }
        QComboBox { background-color: white; color: #1E293B; border: 1px solid #CBD5E1; border-radius: 7px; padding: 7px; min-width: 150px; }
        QComboBox:hover { border: 1px solid #2563EB; }
        QComboBox QAbstractItemView { background-color: white; color: #1E293B; selection-background-color: #DBEAFE; selection-color: #1D4ED8; }
        QTextEdit { background-color: white; color: #1E293B; border: 1px solid #CBD5E1; border-radius: 12px; padding: 12px; font-size: 14px; }
        QLineEdit { background-color: white; color: #1E293B; border: 1px solid #CBD5E1; border-radius: 8px; padding: 9px; font-size: 14px; }
        QLineEdit:focus { border: 1px solid #2563EB; }
        QPushButton { background-color: #2563EB; color: white; border: none; border-radius: 8px; padding: 9px; font-size: 13px; font-weight: bold; }
        QPushButton:hover { background-color: #1D4ED8; }
        QPushButton:pressed { background-color: #1E40AF; }
        QPushButton:disabled { background-color: #94A3B8; color: #E2E8F0; }
        QPushButton#disconnectButton { background-color: #DC2626; }
        QPushButton#disconnectButton:hover { background-color: #B91C1C; }
    )");

    // إظهار/تفعيل خانة IP في وضع Socket فقط
    connect(ui->communicationModeComboBox, &QComboBox::currentTextChanged, this, [this](const QString &mode) {
        serverIpInput->setEnabled(mode == "Socket");
    });

    // زر Connect
    connect(connectButton, &QPushButton::clicked, this, [this]() {
        QString username = usernameInput->text().trimmed();
        if (username.isEmpty()) {
            QMessageBox::warning(this, "Username Required", "Please enter your username first.");
            return;
        }

        QString mode = ui->communicationModeComboBox->currentText();
        if (mode != "Socket") {
            QMessageBox::information(this, "Coming Next", "Shared Memory mode will be connected in the next step.");
            return;
        }

        QString ip = serverIpInput->text().trimmed();
        if (ip.isEmpty()) ip = "127.0.0.1";

        // 1) إنشاء Socket والاتصال بالسيرفر على بورت 8080
        int fd = ::socket(AF_INET, SOCK_STREAM, 0);
        if (fd < 0) {
            QMessageBox::critical(this, "Error", "Failed to create socket.");
            return;
        }

        sockaddr_in servAddr{};
        servAddr.sin_family = AF_INET;
        servAddr.sin_port = htons(8080);
        if (::inet_pton(AF_INET, ip.toUtf8().constData(), &servAddr.sin_addr) <= 0) {
            ::close(fd);
            QMessageBox::warning(this, "Invalid IP", "Please enter a valid IPv4 address.");
            return;
        }

        if (::connect(fd, (sockaddr*)&servAddr, sizeof(servAddr)) < 0) {
            ::close(fd);
            QMessageBox::warning(this, "Connection Failed", "Could not connect to server at " + ip + ":8080");
            return;
        }

        sockFd = fd;
        socketRunning = true;

        ui->connectionStatusLabel->setText("Connected");
        ui->connectionStatusLabel->setStyleSheet("color: #16A34A; font-weight: bold;");
        ui->chatDisplay->append(
            "<span style='color:#64748B;'>Connected as " + username.toHtmlEscaped() +
            " | Server: " + ip.toHtmlEscaped() + ":8080</span>"
        );

        connectButton->setEnabled(false);
        disconnectButton->setEnabled(true);
        usernameInput->setEnabled(false);
        serverIpInput->setEnabled(false);
        ui->communicationModeComboBox->setEnabled(false);

        // 2) Thread استقبال الرسائل وإرسالها لواجهة Qt عبر QueuedConnection
        recvThread = std::thread([this, fd]() {
            char buffer[1024];
            while (socketRunning) {
                memset(buffer, 0, sizeof(buffer));
                int bytes = ::read(fd, buffer, sizeof(buffer) - 1);
                if (bytes <= 0) {
                    if (socketRunning) {
                        QMetaObject::invokeMethod(this, [this]() {
                            stopSocket();
                            resetUiDisconnected();
                            ui->chatDisplay->append("<span style='color:#DC2626;'>Server disconnected</span>");
                        }, Qt::QueuedConnection);
                    }
                    break;
                }

                QString incoming = QString::fromUtf8(buffer, bytes);
                QMetaObject::invokeMethod(this, [this, incoming]() {
                    QString time = QDateTime::currentDateTime().toString("hh:mm");
                    ui->chatDisplay->append(
                        "<p style='margin:8px 0;'>"
                        "<span style='color:#0F172A;'>" + incoming.toHtmlEscaped() + "</span>"
                        "<span style='color:#94A3B8; font-size:11px;'> (" + time + ")</span></p>"
                    );
                }, Qt::QueuedConnection);
            }
        });
    });

    // زر Disconnect
    connect(disconnectButton, &QPushButton::clicked, this, [this]() {
        stopSocket();
        resetUiDisconnected();
        ui->chatDisplay->append("<span style='color:#DC2626;'>Disconnected</span>");
    });

    // زر Send
    connect(ui->sendButton, &QPushButton::clicked, this, [this]() {
        if (sockFd < 0) {
            QMessageBox::warning(this, "Not Connected", "Please connect before sending messages.");
            return;
        }

        QString message = ui->messageInput->text().trimmed();
        if (message.isEmpty()) return;

        QString username = usernameInput->text().trimmed();
        QByteArray payload = (username + ": " + message).toUtf8();
        ::send(sockFd, payload.constData(), payload.size(), 0);

        QString time = QDateTime::currentDateTime().toString("hh:mm");
        ui->chatDisplay->append(
            "<p style='margin:8px 0;'>"
            "<span style='color:#2563EB; font-weight:bold;'>" + username.toHtmlEscaped() + "</span>"
            "<span style='color:#94A3B8; font-size:11px;'> " + time + "</span><br>"
            "<span style='color:#1E293B;'>" + message.toHtmlEscaped() + "</span></p>"
        );

        ui->messageInput->clear();
    });

    connect(ui->messageInput, &QLineEdit::returnPressed, ui->sendButton, &QPushButton::click);
}

void MainWindow::stopSocket()
{
    socketRunning = false;
    if (sockFd >= 0) {
        ::shutdown(sockFd, SHUT_RDWR);
        ::close(sockFd);
        sockFd = -1;
    }
    if (recvThread.joinable()) {
        recvThread.join();
    }
}

void MainWindow::resetUiDisconnected()
{
    ui->connectionStatusLabel->setText("Disconnected");
    ui->connectionStatusLabel->setStyleSheet("color: #DC2626; font-weight: bold;");
    connectButton->setEnabled(true);
    disconnectButton->setEnabled(false);
    usernameInput->setEnabled(true);
    serverIpInput->setEnabled(ui->communicationModeComboBox->currentText() == "Socket");
    ui->communicationModeComboBox->setEnabled(true);
}

MainWindow::~MainWindow()
{
    stopSocket();
    delete ui;
}