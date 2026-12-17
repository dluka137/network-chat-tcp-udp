// Автор: Золотухин М.А. (МГТУ «СТАНКИН», ИДБ-25-10), командный проект TCP/UDP
#include "UdpWindow.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTextEdit>
#include <QTime>
#include <QVBoxLayout>

UdpWindow::UdpWindow(const QString &title, quint16 localPort, quint16 remotePort,
                     QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle(title);
    resize(560, 440);

    localPortEdit_ = new QSpinBox;
    localPortEdit_->setRange(1, 65535);
    localPortEdit_->setValue(localPort);
    openButton_ = new QPushButton;

    QHBoxLayout *row1 = new QHBoxLayout;
    row1->addWidget(new QLabel(tr("Локальный порт:")));
    row1->addWidget(localPortEdit_);
    row1->addWidget(openButton_);
    row1->addStretch();

    remoteHostEdit_ = new QLineEdit("127.0.0.1");
    remotePortEdit_ = new QSpinBox;
    remotePortEdit_->setRange(1, 65535);
    remotePortEdit_->setValue(remotePort);

    QHBoxLayout *row2 = new QHBoxLayout;
    row2->addWidget(new QLabel(tr("Получатель:")));
    row2->addWidget(remoteHostEdit_);
    row2->addWidget(new QLabel(tr("Порт:")));
    row2->addWidget(remotePortEdit_);

    logView_ = new QTextEdit;
    logView_->setReadOnly(true);

    inputEdit_ = new QLineEdit;
    inputEdit_->setPlaceholderText(tr("Введите сообщение..."));
    sendButton_ = new QPushButton(tr("Отправить"));

    QHBoxLayout *bottom = new QHBoxLayout;
    bottom->addWidget(inputEdit_, 1);
    bottom->addWidget(sendButton_);

    QVBoxLayout *main = new QVBoxLayout(this);
    main->addLayout(row1);
    main->addLayout(row2);
    main->addWidget(logView_, 1);
    main->addLayout(bottom);

    connect(openButton_, SIGNAL(clicked()), this, SLOT(onOpenClose()));
    connect(sendButton_, SIGNAL(clicked()), this, SLOT(onSend()));
    connect(inputEdit_, SIGNAL(returnPressed()), this, SLOT(onSend()));

    connect(&peer_, SIGNAL(logMessage(QString)), this, SLOT(appendLog(QString)));
    connect(&peer_, SIGNAL(messageReceived(QString,QString)),
            this, SLOT(onMessageReceived(QString,QString)));

    setOpened(false);
}

UdpWindow::~UdpWindow()
{
    peer_.close();
}

void UdpWindow::setOpened(bool opened)
{
    openButton_->setText(opened ? tr("Закрыть сокет") : tr("Открыть сокет"));
    localPortEdit_->setEnabled(!opened);
    inputEdit_->setEnabled(opened);
    sendButton_->setEnabled(opened);
}

void UdpWindow::onOpenClose()
{
    if (peer_.isOpen()) {
        peer_.close();
        setOpened(false);
        return;
    }
    QString error;
    if (peer_.open(quint16(localPortEdit_->value()), error))
        setOpened(true);
    else
        appendLog(tr("Не удалось открыть сокет: %1").arg(error));
}

void UdpWindow::onSend()
{
    QString text = inputEdit_->text().trimmed();
    if (text.isEmpty())
        return;

    QString error;
    if (peer_.sendMessage(remoteHostEdit_->text(), quint16(remotePortEdit_->value()),
                          text, error)) {
        appendLog(tr("Вы -> %1:%2: %3")
                  .arg(remoteHostEdit_->text()).arg(remotePortEdit_->value()).arg(text));
        inputEdit_->clear();
    } else {
        appendLog(error);
    }
}

void UdpWindow::onMessageReceived(const QString &from, const QString &text)
{
    appendLog(tr("%1: %2").arg(from, text));
}

void UdpWindow::appendLog(const QString &text)
{
    logView_->append(QTime::currentTime().toString("HH:mm:ss") + "  " + text.toHtmlEscaped());
}
