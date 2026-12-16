# Автор: Семиколенов Д.С. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
# Общие настройки сборки всех приложений проекта.
# Используется только заголовочная часть Boost: собирать библиотеки Boost не нужно.

QT       += widgets
CONFIG   += c++17
INCLUDEPATH += $$PWD

win32 {
    # Каталог, в котором лежит папка boost (должен существовать файл <BOOST_ROOT>/boost/asio.hpp).
    # Можно задать переменной среды BOOST_ROOT, по умолчанию C:/boost.
    BOOST_ROOT = $$(BOOST_ROOT)
    isEmpty(BOOST_ROOT): BOOST_ROOT = C:/boost

    INCLUDEPATH += $$BOOST_ROOT
    DEPENDPATH  += $$BOOST_ROOT
    LIBS += -lws2_32 -lwsock32
    DEFINES += _WIN32_WINNT=0x0601
    msvc: QMAKE_CXXFLAGS += /utf-8
} else {
    LIBS += -lpthread
}
