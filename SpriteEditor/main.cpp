#include "mainwindow.h"

#include <QApplication>

/*
    @Date: 03/30/2026
    @Description: Constructs the program and connects the model and view together.
    @Verified By: Brian Keller
*/

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Model m;
    MainWindow w(&m);
    w.show();
    return QCoreApplication::exec();
}
