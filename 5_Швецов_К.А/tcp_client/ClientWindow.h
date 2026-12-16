// Автор: Швецов К.А. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#ifndef CLIENTWINDOW_H
#define CLIENTWINDOW_H

#include <QWidget>
#include "TcpClient.h"

class QLineEdit;
class QSpinBox;
class QPushButton;
class QTextEdit;

// Главное окно TCP-клиента
class ClientWindow : public QWidget
{
    Q_OBJECT

public:
    explicit ClientWindow(QWidget *parent = 0);
    ~ClientWindow();

private slots:
    void onConnectClicked();
    void onSend();
    void onConnected();
    void onDisconnected();
    void onMessageReceived(const QString &text);
    void appendLog(const QString &text);

private:
    void setConnected(bool connected);

    TcpClient client_;
    QLineEdit *hostEdit_;
    QSpinBox *portEdit_;
    QPushButton *connectButton_;
    QTextEdit *logView_;
    QLineEdit *inputEdit_;
    QPushButton *sendButton_;
    bool connected_;
};

#endif // CLIENTWINDOW_H
