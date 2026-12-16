# Автор: Семиколенов Д.С. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
TEMPLATE = subdirs
CONFIG  += ordered

SUBDIRS += tcp_server \
           tcp_client \
           udp_server \
           udp_client
