#include "mainwindow.h"

#include <QApplication>
#include <QLabel>
#include <QMovie>
#include<QTimer>
#include <QSplashScreen>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    MainWindow w;
    w.showMaximized();
 w.show();
    // QPixmap pix(":/img/elcomtodoicon.png");
    // if (pix.isNull()) {
    //     qDebug() << "Splash image not found";
    // }

    // QSplashScreen splash(pix, Qt::WindowStaysOnTopHint);
    // splash.show();

    // Allow splash to render
    a.processEvents();

    // // Show main UI after 2 seconds
    // QTimer::singleShot(1000, [&]() {
    //     splash.close();
             // 🔥 Full window according to screen size
    //    // w.show();
    // });

    return a.exec();
}
