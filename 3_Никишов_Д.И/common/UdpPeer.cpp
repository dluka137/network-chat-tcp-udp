// Автор: Никишов Д.И. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#include "UdpPeer.h"

using boost::asio::ip::udp;

UdpPeer::UdpPeer(QObject *parent)
    : QObject(parent), buffer_(MaxDatagram, '\0'), opened_(false)
{
}

UdpPeer::~UdpPeer()
{
    close();
}

bool UdpPeer::open(quint16 localPort, QString &error)
{
    if (opened_)
        return true;
    try {
        // Конструктор создаёт сокет и привязывает его к локальному адресу и порту
        socket_.reset(new udp::socket(io_.service(), udp::endpoint(udp::v4(), localPort)));
    } catch (const boost::system::system_error &e) {
        socket_.reset();
        error = QString::fromLocal8Bit(e.what());
        return false;
    }
    doReceive();
    io_.start();
    opened_ = true;
    emit logMessage(tr("Сокет открыт, локальный порт %1").arg(localPort));
    return true;
}

void UdpPeer::close()
{
    if (!opened_)
        return;
    postTo(io_.service(), boost::bind(&UdpPeer::doClose, this));
    io_.stop();
    socket_.reset();
    opened_ = false;
    emit logMessage(tr("Сокет закрыт"));
}

bool UdpPeer::sendMessage(const QString &host, quint16 port, const QString &text,
                          QString &error)
{
    if (!opened_) {
        error = tr("Сокет не открыт");
        return false;
    }
    std::string hostText = host.trimmed().toStdString();
    if (hostText == "localhost")
        hostText = "127.0.0.1";

    boost::system::error_code ec;
    boost::asio::ip::address address = parseAddress(hostText, ec);
    if (ec) {
        error = tr("Некорректный IP-адрес: %1").arg(host);
        return false;
    }

    QString clean = text;
    clean.replace('\n', ' ');
    boost::shared_ptr<std::string> data(new std::string(clean.toUtf8().toStdString()));
    postTo(io_.service(),
           boost::bind(&UdpPeer::doSend, this, udp::endpoint(address, port), data));
    return true;
}

void UdpPeer::doReceive()
{
    socket_->async_receive_from(
        boost::asio::buffer(&buffer_[0], buffer_.size()), sender_,
        boost::bind(&UdpPeer::handleReceive, this,
                    boost::asio::placeholders::error,
                    boost::asio::placeholders::bytes_transferred));
}

void UdpPeer::handleReceive(const boost::system::error_code &ec, std::size_t bytes)
{
    if (ec == boost::asio::error::operation_aborted)
        return;                                    // сокет закрыт

    if (!ec) {
        QString from = QString::fromStdString(sender_.address().to_string())
                       + ":" + QString::number(sender_.port());
        emit messageReceived(from, QString::fromUtf8(buffer_.data(), int(bytes)));
    } else {
        // например, ICMP "порт недоступен" в Windows - продолжаем приём
        emit logMessage(tr("Ошибка приёма: %1").arg(errorText(ec)));
    }
    doReceive();
}

void UdpPeer::doSend(udp::endpoint destination, boost::shared_ptr<std::string> data)
{
    if (!socket_ || !socket_->is_open())
        return;
    socket_->async_send_to(boost::asio::buffer(*data), destination,
        boost::bind(&UdpPeer::handleSend, this, data,
                    boost::asio::placeholders::error,
                    boost::asio::placeholders::bytes_transferred));
}

void UdpPeer::handleSend(boost::shared_ptr<std::string> /*data*/,
                         const boost::system::error_code &ec, std::size_t /*bytes*/)
{
    if (ec && ec != boost::asio::error::operation_aborted)
        emit logMessage(tr("Ошибка отправки: %1").arg(errorText(ec)));
}

void UdpPeer::doClose()
{
    if (socket_) {
        boost::system::error_code ec;
        socket_->close(ec);
    }
}
