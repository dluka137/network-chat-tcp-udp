// Автор: Золотухин М.А. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#ifndef UDPWINDOW_H
#define UDPWINDOW_H

#include <QWidget>
#include "UdpPeer.h"

class QSpinBox;
class QLineEdit;
class QPushButton;
class QTextEdit;

// Окно UDP-узла. Клиент и сервер UDP используют один и тот же класс
// и отличаются только заголовком и портами по умолчанию.
class UdpWindow : public QWidget
{
    Q_OBJECT

public:
    UdpWindow(const QString &title, quint16 localPort, quint16 remotePort,
              QWidget *parent = 0);
    ~UdpWindow();

private slots:
    void onOpenClose();
    void onSend();
    void onMessageReceived(const QString &from, const QString &text);
    void appendLog(const QString &text);

private:
    void setOpened(bool opened);

    UdpPeer peer_;
    QSpinBox *localPortEdit_;
    QPushButton *openButton_;
    QLineEdit *remoteHostEdit_;
    QSpinBox *remotePortEdit_;
    QTextEdit *logView_;
    QLineEdit *inputEdit_;
    QPushButton *sendButton_;
};

#endif // UDPWINDOW_H
