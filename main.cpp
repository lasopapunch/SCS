#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QPixmap pixmap(":/resources/img/SCSLogo_dark.png");
    QIcon Icon(pixmap.scaledToWidth(64,Qt::SmoothTransformation));
    a.setWindowIcon(Icon);
    MainWindow w;
    w.showMaximized();
    return a.exec();
}
