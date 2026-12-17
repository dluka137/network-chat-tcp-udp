// Автор: Лукашов Д.Р. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#ifndef TCPSERVER_H
#define TCPSERVER_H

#include <map>
#include <string>
#include <QObject>
#include <QString>
#include "asio_compat.h"

class TcpSession;

// Асинхронный TCP-сервер на Boost::Asio.
// Принимает подключения нескольких клиентов, получает от них текстовые
// сообщения (одно сообщение = одна строка, разделитель '\n', кодировка UTF-8)
// и позволяет отправлять ответы выбранному клиенту или всем сразу.
// Сигналы испускаются из потока Asio; в GUI они доставляются через очередь событий Qt.
class TcpServer : public QObject
{
    Q_OBJECT

public:
    explicit TcpServer(QObject *parent = 0);
    ~TcpServer();

    bool start(quint16 port, QString &error);
    void stop();
    bool isRunning() const { return running_; }

    // clientId < 0 - отправить всем подключённым клиентам
    void sendMessage(int clientId, const QString &text);

signals:
    void logMessage(const QString &text);
    void clientConnected(int id, const QString &address);
    void clientDisconnected(int id);
    void messageReceived(int id, const QString &text);

private:
    friend class TcpSession;

    // Выполняются только в потоке Asio
    void startAccept();
    void handleAccept(boost::shared_ptr<TcpSession> session,
                      const boost::system::error_code &ec);
    void doSend(int clientId, std::string data);
    void doShutdown();
    void onSessionMessage(int id, const std::string &line);
    void onSessionClosed(int id, const boost::system::error_code &ec);

    typedef std::map<int, boost::shared_ptr<TcpSession> > SessionMap;

    IoThread io_;
    boost::scoped_ptr<boost::asio::ip::tcp::acceptor> acceptor_;
    SessionMap sessions_;
    int nextId_;
    bool running_;
};

#endif // TCPSERVER_H
