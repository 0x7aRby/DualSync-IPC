#include "mainwindow.h"

#include <QApplication>

#include <csignal>

int main(int argc, char *argv[])
{
    std::signal(SIGPIPE, SIG_IGN);

    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return QApplication::exec();
}
