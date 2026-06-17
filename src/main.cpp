#include <QApplication>
#include <QFile>
#include <QStyleFactory>
#include <QTextStream>
#include "ui/MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);

    QApplication app(argc, argv);
    
    app.setApplicationName("FileDiff Pro");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("VibeCoding");
    app.setStyle(QStyleFactory::create("Fusion"));

    QFile styleFile(":/styles/dark.qss");
    if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&styleFile);
        app.setStyleSheet(stream.readAll());
    }
    
    MainWindow window;
    window.show();
    
    return app.exec();
}