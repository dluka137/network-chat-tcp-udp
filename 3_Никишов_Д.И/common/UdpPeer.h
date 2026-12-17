// Автор: Никишов Д.И. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#ifndef UDPPEER_H
#define UDPPEER_H

#include <string>
#include <QObject>
#include <QString>
#include "asio_compat.h"

// Асинхронный UDP-узел на Boost::Asio.
// Клиент и сервер UDP устроены одинаково: оба привязываются к локальному порту,
// могут отправлять датаграммы на удалённый адрес и принимать входящие.
// Одно сообщение = одна датаграмма (текст в кодировке UTF-8).
class UdpPeer : public QObject
{
    Q_OBJECT

public:
    explicit UdpPeer(QObject *parent = 0);
    ~UdpPeer();

    bool open(quint16 localPort, QString &error);
    void close();
    bool isOpen() const { return opened_; }

    bool sendMessage(const QString &host, quint16 port, const QString &text, QString &error);

signals:
    void logMessage(const QString &text);
    void messageReceived(const QString &from, const QString &text);

private:
    // Выполняются только в потоке Asio
    void doReceive();
    void handleReceive(const boost::system::error_code &ec, std::size_t bytes);
    void doSend(boost::asio::ip::udp::endpoint destination,
                boost::shared_ptr<std::string> data);
    void handleSend(boost::shared_ptr<std::string> data,
                    const boost::system::error_code &ec, std::size_t bytes);
    void doClose();

    enum { MaxDatagram = 65507 };

    IoThread io_;
    boost::scoped_ptr<boost::asio::ip::udp::socket> socket_;
    boost::asio::ip::udp::endpoint sender_;
    std::string buffer_;
    bool opened_;
};

#endif // UDPPEER_H
