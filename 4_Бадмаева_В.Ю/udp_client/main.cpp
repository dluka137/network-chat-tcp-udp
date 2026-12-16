// Автор: Бадмаева В.Ю. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#include <QApplication>
#include "UdpWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    // Порты по умолчанию: клиент слушает 5002 и пишет на 5001, сервер - наоборот
    UdpWindow window(QObject::tr("UDP-клиент"), 5002, 5001);
    window.show();
    return app.exec();
}
