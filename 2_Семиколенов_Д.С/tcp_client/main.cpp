// Автор: Семиколенов Д.С. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#include <QApplication>
#include "ClientWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    ClientWindow window;
    window.show();
    return app.exec();
}
