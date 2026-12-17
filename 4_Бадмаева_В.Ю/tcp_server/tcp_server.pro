# Автор: Бадмаева В.Ю. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
include(../common/common.pri)

TEMPLATE = app
TARGET   = tcp_server

HEADERS += ServerWindow.h \
           ../common/asio_compat.h \
           ../common/TcpServer.h

SOURCES += main.cpp \
           ServerWindow.cpp \
           ../common/TcpServer.cpp
