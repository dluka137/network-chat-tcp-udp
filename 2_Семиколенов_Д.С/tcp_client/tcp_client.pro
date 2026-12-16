# Автор: Семиколенов Д.С. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
include(../common/common.pri)

TEMPLATE = app
TARGET   = tcp_client

HEADERS += ClientWindow.h \
           ../common/asio_compat.h \
           ../common/TcpClient.h

SOURCES += main.cpp \
           ClientWindow.cpp \
           ../common/TcpClient.cpp
