#include <QApplication>
#include "ui/MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    app.setApplicationName("FileDiff Pro");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("VibeCoding");
    
    MainWindow window;
    window.show();
    
    return app.exec();
}