// Автор: Семиколенов Д.С. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#include "TcpClient.h"

#include <istream>

using boost::asio::ip::tcp;

TcpClient::TcpClient(QObject *parent)
    : QObject(parent), active_(false), connected_(false)
{
}

TcpClient::~TcpClient()
{
    disconnectFromServer();
}

void TcpClient::connectToServer(const QString &host, quint16 port)
{
    if (active_)
        disconnectFromServer();

    std::string hostText = host.trimmed().toStdString();
    if (hostText == "localhost")
        hostText = "127.0.0.1";

    boost::system::error_code ec;
    boost::asio::ip::address address = parseAddress(hostText, ec);
    if (ec) {
        emit logMessage(tr("Некорректный IP-адрес: %1").arg(host));
        emit disconnected();
        return;
    }

    socket_.reset(new tcp::socket(io_.service()));
    readBuf_.consume(readBuf_.size());
    writeQueue_.clear();
    connected_ = false;

    // Операция запускается до старта потока: сам вызов не блокирует,
    // обработчик будет вызван в потоке Asio.
    socket_->async_connect(tcp::endpoint(address, port),
        boost::bind(&TcpClient::handleConnect, this, boost::asio::placeholders::error));
    io_.start();
    active_ = true;
    emit logMessage(tr("Подключение к %1:%2...").arg(host).arg(port));
}

void TcpClient::disconnectFromServer()
{
    if (!active_)
        return;
    postTo(io_.service(), boost::bind(&TcpClient::doClose, this));
    io_.stop();
    socket_.reset();
    active_ = false;
}

void TcpClient::sendMessage(const QString &text)
{
    if (!active_)
        return;
    QString clean = text;
    clean.replace('\n', ' ');
    std::string data = clean.toUtf8().toStdString();
    data += '\n';
    postTo(io_.service(), boost::bind(&TcpClient::doSend, this, data));
}

void TcpClient::handleConnect(const boost::system::error_code &ec)
{
    if (ec == boost::asio::error::operation_aborted)
        return;
    if (ec) {
        emit logMessage(tr("Не удалось подключиться: %1").arg(errorText(ec)));
        emit disconnected();
        return;
    }
    connected_ = true;
    emit logMessage(tr("Соединение установлено"));
    emit connected();
    doRead();
}

void TcpClient::doRead()
{
    boost::asio::async_read_until(*socket_, readBuf_, '\n',
        boost::bind(&TcpClient::handleRead, this,
                    boost::asio::placeholders::error,
                    boost::asio::placeholders::bytes_transferred));
}

void TcpClient::handleRead(const boost::system::error_code &ec, std::size_t /*bytes*/)
{
    if (ec == boost::asio::error::operation_aborted)
        return;
    if (ec) {
        connected_ = false;
        emit logMessage(tr("Соединение закрыто (%1)").arg(errorText(ec)));
        emit disconnected();
        return;
    }
    std::istream is(&readBuf_);
    std::string line;
    std::getline(is, line);
    if (!line.empty() && line[line.size() - 1] == '\r')
        line.erase(line.size() - 1);

    emit messageReceived(QString::fromUtf8(line.c_str(), int(line.size())));
    doRead();
}

void TcpClient::doSend(std::string data)
{
    if (!connected_)
        return;
    bool idle = writeQueue_.empty();
    writeQueue_.push_back(data);
    if (idle)
        doWrite();
}

void TcpClient::doWrite()
{
    boost::asio::async_write(*socket_, boost::asio::buffer(writeQueue_.front()),
        boost::bind(&TcpClient::handleWrite, this,
                    boost::asio::placeholders::error,
                    boost::asio::placeholders::bytes_transferred));
}

void TcpClient::handleWrite(const boost::system::error_code &ec, std::size_t /*bytes*/)
{
    if (ec == boost::asio::error::operation_aborted)
        return;
    if (ec) {
        connected_ = false;
        emit logMessage(tr("Ошибка отправки: %1").arg(errorText(ec)));
        emit disconnected();
        return;
    }
    writeQueue_.pop_front();
    if (!writeQueue_.empty())
        doWrite();
}

void TcpClient::doClose()
{
    connected_ = false;
    if (socket_) {
        boost::system::error_code ec;
        socket_->shutdown(tcp::socket::shutdown_both, ec);
        socket_->close(ec);
    }
}
