// Автор: Золотухин М.А. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#ifndef ASIO_COMPAT_H
#define ASIO_COMPAT_H

// Общий заголовочный файл: подключает Boost::Asio и скрывает различия между
// старыми (io_service, Boost 1.57) и новыми (io_context, Boost >= 1.66) версиями.

#include <boost/version.hpp>
#include <boost/asio.hpp>

#define BOOST_BIND_GLOBAL_PLACEHOLDERS
#include <boost/bind.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/scoped_ptr.hpp>
#include <boost/enable_shared_from_this.hpp>

#include <string>
#include <thread>
#include <QString>

#if BOOST_VERSION >= 106600
typedef boost::asio::io_context AsioService;
#else
typedef boost::asio::io_service AsioService;
#endif

// Передача функции на выполнение в потоке, обслуживающем AsioService.
template <typename Handler>
inline void postTo(AsioService &service, Handler handler)
{
#if BOOST_VERSION >= 106600
    boost::asio::post(service, handler);
#else
    service.post(handler);
#endif
}

// Разбор IP-адреса из строки.
inline boost::asio::ip::address parseAddress(const std::string &text,
                                             boost::system::error_code &ec)
{
#if BOOST_VERSION >= 106600
    return boost::asio::ip::make_address(text, ec);
#else
    return boost::asio::ip::address::from_string(text, ec);
#endif
}

// Текст ошибки в виде QString (сообщения ОС приходят в локальной кодировке).
inline QString errorText(const boost::system::error_code &ec)
{
    return QString::fromLocal8Bit(ec.message().c_str());
}

// Объект, не дающий AsioService завершить run(), пока нет отложенных операций.
class WorkGuard
{
public:
    explicit WorkGuard(AsioService &service)
#if BOOST_VERSION >= 106600
        : work_(boost::asio::make_work_guard(service))
#else
        : work_(new AsioService::work(service))
#endif
    {
    }

private:
#if BOOST_VERSION >= 106600
    boost::asio::executor_work_guard<AsioService::executor_type> work_;
#else
    boost::scoped_ptr<AsioService::work> work_;
#endif
};

// AsioService + отдельный поток (std::thread), в котором выполняется run().
// Все обработчики асинхронных операций вызываются в этом потоке.
class IoThread
{
public:
    IoThread() {}
    ~IoThread() { stop(); }

    AsioService &service() { return io_; }
    bool running() const { return thread_.joinable(); }

    void start()
    {
        if (thread_.joinable())
            return;
#if BOOST_VERSION >= 106600
        io_.restart();
#else
        io_.reset();
#endif
        guard_.reset(new WorkGuard(io_));
        thread_ = std::thread(&IoThread::run, this);
    }

    // Снимает "нагрузку" и ждёт, пока будут выполнены все обработчики.
    // Перед вызовом нужно закрыть сокеты, иначе run() не завершится.
    void stop()
    {
        if (!thread_.joinable())
            return;
        guard_.reset();
        thread_.join();
    }

private:
    void run()
    {
        try {
            io_.run();
        } catch (...) {
        }
    }

    AsioService io_;
    boost::scoped_ptr<WorkGuard> guard_;
    std::thread thread_;
};

#endif // ASIO_COMPAT_H
