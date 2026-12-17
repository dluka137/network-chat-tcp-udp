// Автор: Бадмаева В.Ю. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#include <QApplication>
#include "ServerWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    ServerWindow window;
    window.show();
    return app.exec();
}
