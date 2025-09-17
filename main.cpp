#include "mainwindow.h"

#include <QApplication>
#include <QFile>
#include <QTextStream>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    
    // Load stylesheet
    QFile file(":/stylesheet.qss");
    if (!file.exists()) {
        file.setFileName("stylesheet.qss");
    }
    
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        QString stylesheet = stream.readAll();
        a.setStyleSheet(stylesheet);
        file.close();
    }
    
    MainWindow w;
    w.show();
    return a.exec();
}