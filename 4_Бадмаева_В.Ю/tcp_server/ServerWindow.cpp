// Автор: Бадмаева В.Ю. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#include "ServerWindow.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTextEdit>
#include <QTime>
#include <QVBoxLayout>

ServerWindow::ServerWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle(tr("TCP-сервер"));
    resize(520, 420);

    portEdit_ = new QSpinBox;
    portEdit_->setRange(1, 65535);
    portEdit_->setValue(5000);
    startButton_ = new QPushButton;

    QHBoxLayout *top = new QHBoxLayout;
    top->addWidget(new QLabel(tr("Порт:")));
    top->addWidget(portEdit_);
    top->addWidget(startButton_);
    top->addStretch();

    logView_ = new QTextEdit;
    logView_->setReadOnly(true);

    clientsBox_ = new QComboBox;
    inputEdit_ = new QLineEdit;
    inputEdit_->setPlaceholderText(tr("Введите ответ..."));
    sendButton_ = new QPushButton(tr("Отправить"));

    QHBoxLayout *bottom = new QHBoxLayout;
    bottom->addWidget(clientsBox_);
    bottom->addWidget(inputEdit_, 1);
    bottom->addWidget(sendButton_);

    QVBoxLayout *main = new QVBoxLayout(this);
    main->addLayout(top);
    main->addWidget(logView_, 1);
    main->addLayout(bottom);

    connect(startButton_, SIGNAL(clicked()), this, SLOT(onStartStop()));
    connect(sendButton_, SIGNAL(clicked()), this, SLOT(onSend()));
    connect(inputEdit_, SIGNAL(returnPressed()), this, SLOT(onSend()));

    // Сигналы сервера испускаются из потока Asio, Qt доставит их в поток GUI
    connect(&server_, SIGNAL(logMessage(QString)), this, SLOT(appendLog(QString)));
    connect(&server_, SIGNAL(clientConnected(int,QString)),
            this, SLOT(onClientConnected(int,QString)));
    connect(&server_, SIGNAL(clientDisconnected(int)),
            this, SLOT(onClientDisconnected(int)));
    connect(&server_, SIGNAL(messageReceived(int,QString)),
            this, SLOT(onMessageReceived(int,QString)));

    setRunning(false);
}

ServerWindow::~ServerWindow()
{
    server_.stop();      // остановка потока Asio до разрушения виджетов
}

void ServerWindow::setRunning(bool running)
{
    startButton_->setText(running ? tr("Остановить") : tr("Запустить"));
    portEdit_->setEnabled(!running);
    inputEdit_->setEnabled(running);
    sendButton_->setEnabled(running);
    clientsBox_->setEnabled(running);
    if (!running) {
        clientsBox_->clear();
    } else if (clientsBox_->count() == 0) {
        clientsBox_->addItem(tr("Все клиенты"), -1);
    }
}

void ServerWindow::onStartStop()
{
    if (server_.isRunning()) {
        server_.stop();
        setRunning(false);
        return;
    }
    QString error;
    if (server_.start(quint16(portEdit_->value()), error)) {
        setRunning(true);
    } else {
        appendLog(tr("Не удалось запустить сервер: %1").arg(error));
    }
}

void ServerWindow::onSend()
{
    QString text = inputEdit_->text().trimmed();
    if (text.isEmpty() || !server_.isRunning())
        return;

    int id = clientsBox_->itemData(clientsBox_->currentIndex()).toInt();
    server_.sendMessage(id, text);
    appendLog(tr("Сервер -> %1: %2").arg(clientsBox_->currentText(), text));
    inputEdit_->clear();
}

void ServerWindow::onClientConnected(int id, const QString &address)
{
    if (!server_.isRunning())
        return;
    clientsBox_->addItem(tr("Клиент #%1 (%2)").arg(id).arg(address), id);
}

void ServerWindow::onClientDisconnected(int id)
{
    int index = clientsBox_->findData(id);
    if (index >= 0)
        clientsBox_->removeItem(index);
}

void ServerWindow::onMessageReceived(int id, const QString &text)
{
    appendLog(tr("Клиент #%1: %2").arg(id).arg(text));
}

void ServerWindow::appendLog(const QString &text)
{
    logView_->append(QTime::currentTime().toString("HH:mm:ss") + "  " + text.toHtmlEscaped());
}
