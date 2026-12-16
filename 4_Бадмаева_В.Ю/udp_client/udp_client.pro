# Автор: Бадмаева В.Ю. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
include(../common/common.pri)

TEMPLATE = app
TARGET   = udp_client

HEADERS += ../common/asio_compat.h \
           ../common/UdpPeer.h \
           ../common/UdpWindow.h

SOURCES += main.cpp \
           ../common/UdpPeer.cpp \
           ../common/UdpWindow.cpp
