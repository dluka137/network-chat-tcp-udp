// Автор: Лукашов Д.Р. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#include "TcpServer.h"

#include <deque>
#include <istream>

using boost::asio::ip::tcp;

// ---------------------------------------------------------------------------
// TcpSession - одно подключение клиента
// ---------------------------------------------------------------------------
class TcpSession : public boost::enable_shared_from_this<TcpSession>
{
public:
    TcpSession(AsioService &io, TcpServer &owner, int id)
        : socket_(io), owner_(owner), id_(id)
    {
    }

    tcp::socket &socket() { return socket_; }
    int id() const { return id_; }

    void start() { doRead(); }

    void send(const std::string &line)
    {
        bool idle = writeQueue_.empty();
        writeQueue_.push_back(line);
        if (idle)
            doWrite();
    }

    void close()
    {
        boost::system::error_code ec;
        socket_.shutdown(tcp::socket::shutdown_both, ec);
        socket_.close(ec);
    }

private:
    void doRead()
    {
        boost::asio::async_read_until(socket_, readBuf_, '\n',
            boost::bind(&TcpSession::handleRead, shared_from_this(),
                        boost::asio::placeholders::error,
                        boost::asio::placeholders::bytes_transferred));
    }

    void handleRead(const boost::system::error_code &ec, std::size_t /*bytes*/)
    {
        if (ec) {
            owner_.onSessionClosed(id_, ec);
            return;
        }
        std::istream is(&readBuf_);
        std::string line;
        std::getline(is, line);
        if (!line.empty() && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);

        owner_.onSessionMessage(id_, line);
        doRead();
    }

    void doWrite()
    {
        boost::asio::async_write(socket_, boost::asio::buffer(writeQueue_.front()),
            boost::bind(&TcpSession::handleWrite, shared_from_this(),
                        boost::asio::placeholders::error,
                        boost::asio::placeholders::bytes_transferred));
    }

    void handleWrite(const boost::system::error_code &ec, std::size_t /*bytes*/)
    {
        if (ec) {
            owner_.onSessionClosed(id_, ec);
            return;
        }
        writeQueue_.pop_front();
        if (!writeQueue_.empty())
            doWrite();
    }

    tcp::socket socket_;
    boost::asio::streambuf readBuf_;
    std::deque<std::string> writeQueue_;
    TcpServer &owner_;
    int id_;
};

// ---------------------------------------------------------------------------
// TcpServer
// ---------------------------------------------------------------------------
TcpServer::TcpServer(QObject *parent)
    : QObject(parent), nextId_(1), running_(false)
{
}

TcpServer::~TcpServer()
{
    stop();
}

bool TcpServer::start(quint16 port, QString &error)
{
    if (running_)
        return true;

#ifdef Q_OS_WIN
    const bool reuseAddr = false;   // в Windows SO_REUSEADDR позволяет занять уже используемый порт
#else
    const bool reuseAddr = true;
#endif
    try {
        acceptor_.reset(new tcp::acceptor(io_.service(), tcp::endpoint(tcp::v4(), port), reuseAddr));
    } catch (const boost::system::system_error &e) {
        acceptor_.reset();
        error = QString::fromLocal8Bit(e.what());
        return false;
    }

    nextId_ = 1;
    startAccept();      // ставим первый async_accept в очередь
    io_.start();        // запускаем поток, выполняющий io_service::run()
    running_ = true;
    emit logMessage(tr("Сервер запущен, порт %1. Ожидание подключений...").arg(port));
    return true;
}

void TcpServer::stop()
{
    if (!running_)
        return;
    postTo(io_.service(), boost::bind(&TcpServer::doShutdown, this));
    io_.stop();
    acceptor_.reset();
    running_ = false;
    emit logMessage(tr("Сервер остановлен"));
}

void TcpServer::sendMessage(int clientId, const QString &text)
{
    if (!running_)
        return;
    QString clean = text;
    clean.replace('\n', ' ');
    std::string data = clean.toUtf8().toStdString();
    data += '\n';
    postTo(io_.service(), boost::bind(&TcpServer::doSend, this, clientId, data));
}

void TcpServer::startAccept()
{
    boost::shared_ptr<TcpSession> session(new TcpSession(io_.service(), *this, nextId_++));
    acceptor_->async_accept(session->socket(),
        boost::bind(&TcpServer::handleAccept, this, session,
                    boost::asio::placeholders::error));
}

void TcpServer::handleAccept(boost::shared_ptr<TcpSession> session,
                             const boost::system::error_code &ec)
{
    if (ec == boost::asio::error::operation_aborted)
        return;                                   // acceptor закрыт при остановке

    if (!ec) {
        boost::system::error_code e2;
        tcp::endpoint ep = session->socket().remote_endpoint(e2);
        QString address = e2 ? QString("?")
            : QString::fromStdString(ep.address().to_string()) + ":" + QString::number(ep.port());

        sessions_[session->id()] = session;
        emit clientConnected(session->id(), address);
        emit logMessage(tr("Клиент #%1 подключился (%2)").arg(session->id()).arg(address));
        session->start();
    } else {
        emit logMessage(tr("Ошибка при приёме подключения: %1").arg(errorText(ec)));
    }

    if (acceptor_ && acceptor_->is_open())
        startAccept();                            // ждём следующего клиента
}

void TcpServer::doSend(int clientId, std::string data)
{
    if (clientId < 0) {
        for (SessionMap::iterator it = sessions_.begin(); it != sessions_.end(); ++it)
            it->second->send(data);
        return;
    }
    SessionMap::iterator it = sessions_.find(clientId);
    if (it != sessions_.end())
        it->second->send(data);
}

void TcpServer::doShutdown()
{
    boost::system::error_code ec;
    if (acceptor_)
        acceptor_->close(ec);

    for (SessionMap::iterator it = sessions_.begin(); it != sessions_.end(); ++it) {
        it->second->close();
        emit clientDisconnected(it->first);
    }
    sessions_.clear();
}

void TcpServer::onSessionMessage(int id, const std::string &line)
{
    emit messageReceived(id, QString::fromUtf8(line.c_str(), int(line.size())));
}

void TcpServer::onSessionClosed(int id, const boost::system::error_code &ec)
{
    SessionMap::iterator it = sessions_.find(id);
    if (it == sessions_.end())
        return;                                   // уже удалён

    it->second->close();
    sessions_.erase(it);
    emit clientDisconnected(id);
    emit logMessage(tr("Клиент #%1 отключился (%2)").arg(id).arg(errorText(ec)));
}
