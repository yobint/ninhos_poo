#include <QApplication>
#include "NestWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    NestWindow w;
    w.show();
    return app.exec();
}