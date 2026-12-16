// Автор: Бадмаева В.Ю. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#include <QApplication>
#include "UdpWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    // Порты по умолчанию: сервер слушает 5001 и пишет на 5002, клиент - наоборот
    UdpWindow window(QObject::tr("UDP-сервер"), 5001, 5002);
    window.show();
    return app.exec();
}
