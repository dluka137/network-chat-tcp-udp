// Автор: Бадмаева В.Ю. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#ifndef SERVERWINDOW_H
#define SERVERWINDOW_H

#include <QWidget>
#include "TcpServer.h"

class QSpinBox;
class QPushButton;
class QComboBox;
class QTextEdit;
class QLineEdit;

// Главное окно TCP-сервера
class ServerWindow : public QWidget
{
    Q_OBJECT

public:
    explicit ServerWindow(QWidget *parent = 0);
    ~ServerWindow();

private slots:
    void onStartStop();
    void onSend();
    void onClientConnected(int id, const QString &address);
    void onClientDisconnected(int id);
    void onMessageReceived(int id, const QString &text);
    void appendLog(const QString &text);

private:
    void setRunning(bool running);

    TcpServer server_;
    QSpinBox *portEdit_;
    QPushButton *startButton_;
    QComboBox *clientsBox_;
    QTextEdit *logView_;
    QLineEdit *inputEdit_;
    QPushButton *sendButton_;
};

#endif // SERVERWINDOW_H
