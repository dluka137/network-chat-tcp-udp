# Никишов Д.И.
Обёртка над Asio, сетевая часть UDP.

| Файл | Назначение |
|---|---|
| `common/asio_compat.h` | IoThread (io_service + work + поток), postTo, разбор IP-адреса, совместимость io_service/io_context |
| `common/UdpPeer.h/.cpp` | UDP-узел (async_receive_from, async_send_to) |
