# Семиколенов Д.С.
Клиентская часть TCP, запуск TCP-клиента, решение и общие настройки сборки.

| Файл | Назначение |
|---|---|
| `common/TcpClient.h/.cpp` | TCP-клиент (async_connect, циклическое чтение, очередь отправки) |
| `tcp_client/main.cpp`, `tcp_client/tcp_client.pro` | Точка входа и проект приложения TCP-клиента |
| `network-chat.pro`, `common/common.pri` | Решение (subdirs) и общие настройки сборки (Qt, C++17, Boost) |
