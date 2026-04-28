#include "QtEffectTestDemo.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QtEffectTestDemo window;
    window.show();
    return app.exec();
}
