// Автор: Семиколенов Д.С. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#ifndef TCPCLIENT_H
#define TCPCLIENT_H

#include <deque>
#include <string>
#include <QObject>
#include <QString>
#include "asio_compat.h"

// Асинхронный TCP-клиент на Boost::Asio.
// Инициирует соединение с сервером, отправляет текстовые сообщения и принимает ответы.
// Формат сообщения: одна строка UTF-8, завершённая символом '\n'.
class TcpClient : public QObject
{
    Q_OBJECT

public:
    explicit TcpClient(QObject *parent = 0);
    ~TcpClient();

    void connectToServer(const QString &host, quint16 port);
    void disconnectFromServer();
    bool isActive() const { return active_; }

    void sendMessage(const QString &text);

signals:
    void logMessage(const QString &text);
    void connected();
    void disconnected();                 // соединение разорвано или не удалось
    void messageReceived(const QString &text);

private:
    // Выполняются только в потоке Asio
    void handleConnect(const boost::system::error_code &ec);
    void doRead();
    void handleRead(const boost::system::error_code &ec, std::size_t bytes);
    void doSend(std::string data);
    void doWrite();
    void handleWrite(const boost::system::error_code &ec, std::size_t bytes);
    void doClose();

    IoThread io_;
    boost::scoped_ptr<boost::asio::ip::tcp::socket> socket_;
    boost::asio::streambuf readBuf_;
    std::deque<std::string> writeQueue_;
    bool active_;                        // поток Asio запущен
    bool connected_;                     // соединение установлено (доступ только из потока Asio)
};

#endif // TCPCLIENT_H
