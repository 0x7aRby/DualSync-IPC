
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDateTime>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QWidget>
#include <QStringList>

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
    ui->chatDisplay->setPlaceholderText(
        "Your conversation will appear here..."
        );

    ui->titleLabel->setText("OS Chat System");
    ui->modeLabel->setText("Communication Method");

    ui->connectionStatusLabel->setText("Disconnected");

    ui->sendButton->setText("Send");
    ui->sendButton->setCursor(Qt::PointingHandCursor);

    ui->messageInput->setPlaceholderText(
        "Type your message here..."
        );

    QWidget *central = ui->centralwidget;

    ui->titleLabel->setGeometry(20, 15, 400, 40);

    ui->modeLabel->setGeometry(20, 65, 150, 30);

    ui->communicationModeComboBox->setGeometry(
        180, 65, 180, 32
        );

    ui->connectionStatusLabel->setGeometry(
        600, 65, 180, 30
        );

    usernameInput = new QLineEdit(central);
    usernameInput->setObjectName("usernameInput");
    usernameInput->setGeometry(20, 110, 250, 35);
    usernameInput->setPlaceholderText("Enter your username");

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

        QMainWindow {
            background-color: #F1F5F9;
        }

        QWidget#centralwidget {
            background-color: #F1F5F9;
        }

        QLabel {
            color: #334155;
            font-size: 13px;
        }

        QLabel#titleLabel {
            color: #172554;
            font-size: 26px;
            font-weight: bold;
        }

        QLabel#connectionStatusLabel {
            color: #DC2626;
            font-size: 13px;
            font-weight: bold;
        }

        QLabel#modeLabel {
            color: #334155;
            font-size: 13px;
            font-weight: bold;
        }

        QComboBox {
            background-color: white;
            color: #1E293B;
            border: 1px solid #CBD5E1;
            border-radius: 7px;
            padding: 7px;
            min-width: 150px;
        }

        QComboBox:hover {
            border: 1px solid #2563EB;
        }

        QComboBox QAbstractItemView {
            background-color: white;
            color: #1E293B;
            selection-background-color: #DBEAFE;
            selection-color: #1D4ED8;
        }

        QTextEdit {
            background-color: white;
            color: #1E293B;
            border: 1px solid #CBD5E1;
            border-radius: 12px;
            padding: 12px;
            font-size: 14px;
        }

        QLineEdit {
            background-color: white;
            color: #1E293B;
            border: 1px solid #CBD5E1;
            border-radius: 8px;
            padding: 9px;
            font-size: 14px;
        }

        QLineEdit:focus {
            border: 1px solid #2563EB;
        }

        QPushButton {
            background-color: #2563EB;
            color: white;
            border: none;
            border-radius: 8px;
            padding: 9px;
            font-size: 13px;
            font-weight: bold;
        }

        QPushButton:hover {
            background-color: #1D4ED8;
        }

        QPushButton:pressed {
            background-color: #1E40AF;
        }

        QPushButton:disabled {
            background-color: #94A3B8;
            color: #E2E8F0;
        }

        QPushButton#disconnectButton {
            background-color: #DC2626;
        }

        QPushButton#disconnectButton:hover {
            background-color: #B91C1C;
        }

    )");

    connect(connectButton, &QPushButton::clicked, this, [this]() {

        QString username = usernameInput->text().trimmed();

        if (username.isEmpty()) {
            QMessageBox::warning(
                this,
                "Username Required",
                "Please enter your username first."
                );
            return;
        }

        ui->connectionStatusLabel->setText("Waiting for backend");

        ui->connectionStatusLabel->setStyleSheet(
            "color: #D97706; font-weight: bold;"
            );

        ui->chatDisplay->append(
            "<span style='color:#64748B;'>Username: " +
            username.toHtmlEscaped() +
            " | Method: " +
            ui->communicationModeComboBox->currentText().toHtmlEscaped() +
            "</span>"
            );

        connectButton->setEnabled(false);
        disconnectButton->setEnabled(true);

        usernameInput->setEnabled(false);
        ui->communicationModeComboBox->setEnabled(false);
    });

    connect(disconnectButton, &QPushButton::clicked, this, [this]() {

        ui->connectionStatusLabel->setText("Disconnected");

        ui->connectionStatusLabel->setStyleSheet(
            "color: #DC2626; font-weight: bold;"
            );

        ui->chatDisplay->append(
            "<span style='color:#DC2626;'>Disconnected</span>"
            );

        connectButton->setEnabled(true);
        disconnectButton->setEnabled(false);

        usernameInput->setEnabled(true);
        ui->communicationModeComboBox->setEnabled(true);
    });

    connect(ui->sendButton, &QPushButton::clicked, this, [this]() {

        if (connectButton->isEnabled()) {
            QMessageBox::warning(
                this,
                "Not Connected",
                "Please connect before sending messages."
                );
            return;
        }

        QString message = ui->messageInput->text().trimmed();

        if (message.isEmpty()) {
            return;
        }

        QString username = usernameInput->text().toHtmlEscaped();

        QString time = QDateTime::currentDateTime().toString("hh:mm");

        ui->chatDisplay->append(
            "<p style='margin:8px 0;'>"
            "<span style='color:#2563EB; font-weight:bold;'>" +
            username +
            "</span>"
            "<span style='color:#94A3B8; font-size:11px;'> " +
            time +
            "</span><br>"
            "<span style='color:#1E293B;'>" +
            message.toHtmlEscaped() +
            "</span></p>"
            );

        ui->messageInput->clear();
    });

    connect(
        ui->messageInput,
        &QLineEdit::returnPressed,
        ui->sendButton,
        &QPushButton::click
        );
}

MainWindow::~MainWindow()
{
    delete ui;
}
