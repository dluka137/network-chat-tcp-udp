# Золотухин М.А.
Обёртка над Asio и окно UDP.

| Файл | Назначение |
|---|---|
| `common/asio_compat.h` | IoThread (io_service + work + поток), postTo, разбор IP-адреса, совместимость io_service/io_context |
| `common/UdpWindow.h/.cpp` | Общее окно UDP-узла (открытие сокета, отправка и приём сообщений) |
