// Автор: Швецов К.А. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#include "ClientWindow.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTextEdit>
#include <QTime>
#include <QVBoxLayout>

ClientWindow::ClientWindow(QWidget *parent)
    : QWidget(parent), connected_(false)
{
    setWindowTitle(tr("TCP-клиент"));
    resize(520, 420);

    hostEdit_ = new QLineEdit("127.0.0.1");
    portEdit_ = new QSpinBox;
    portEdit_->setRange(1, 65535);
    portEdit_->setValue(5000);
    connectButton_ = new QPushButton;

    QHBoxLayout *top = new QHBoxLayout;
    top->addWidget(new QLabel(tr("Сервер:")));
    top->addWidget(hostEdit_);
    top->addWidget(new QLabel(tr("Порт:")));
    top->addWidget(portEdit_);
    top->addWidget(connectButton_);

    logView_ = new QTextEdit;
    logView_->setReadOnly(true);

    inputEdit_ = new QLineEdit;
    inputEdit_->setPlaceholderText(tr("Введите сообщение..."));
    sendButton_ = new QPushButton(tr("Отправить"));

    QHBoxLayout *bottom = new QHBoxLayout;
    bottom->addWidget(inputEdit_, 1);
    bottom->addWidget(sendButton_);

    QVBoxLayout *main = new QVBoxLayout(this);
    main->addLayout(top);
    main->addWidget(logView_, 1);
    main->addLayout(bottom);

    connect(connectButton_, SIGNAL(clicked()), this, SLOT(onConnectClicked()));
    connect(sendButton_, SIGNAL(clicked()), this, SLOT(onSend()));
    connect(inputEdit_, SIGNAL(returnPressed()), this, SLOT(onSend()));

    connect(&client_, SIGNAL(logMessage(QString)), this, SLOT(appendLog(QString)));
    connect(&client_, SIGNAL(connected()), this, SLOT(onConnected()));
    connect(&client_, SIGNAL(disconnected()), this, SLOT(onDisconnected()));
    connect(&client_, SIGNAL(messageReceived(QString)),
            this, SLOT(onMessageReceived(QString)));

    setConnected(false);
}

ClientWindow::~ClientWindow()
{
    client_.disconnectFromServer();
}

void ClientWindow::setConnected(bool connected)
{
    connected_ = connected;
    connectButton_->setText(client_.isActive() ? tr("Отключиться") : tr("Подключиться"));
    hostEdit_->setEnabled(!client_.isActive());
    portEdit_->setEnabled(!client_.isActive());
    inputEdit_->setEnabled(connected);
    sendButton_->setEnabled(connected);
}

void ClientWindow::onConnectClicked()
{
    if (client_.isActive()) {
        client_.disconnectFromServer();
        appendLog(tr("Отключено пользователем"));
        setConnected(false);
    } else {
        client_.connectToServer(hostEdit_->text(), quint16(portEdit_->value()));
        setConnected(false);            // кнопка станет "Отключиться" до установки соединения
    }
}

void ClientWindow::onSend()
{
    QString text = inputEdit_->text().trimmed();
    if (text.isEmpty() || !connected_)
        return;
    client_.sendMessage(text);
    appendLog(tr("Вы: %1").arg(text));
    inputEdit_->clear();
}

void ClientWindow::onConnected()
{
    setConnected(true);
    inputEdit_->setFocus();
}

void ClientWindow::onDisconnected()
{
    client_.disconnectFromServer();     // останавливает поток Asio (повторный вызов безопасен)
    setConnected(false);
}

void ClientWindow::onMessageReceived(const QString &text)
{
    appendLog(tr("Сервер: %1").arg(text));
}

void ClientWindow::appendLog(const QString &text)
{
    logView_->append(QTime::currentTime().toString("HH:mm:ss") + "  " + text.toHtmlEscaped());
}
