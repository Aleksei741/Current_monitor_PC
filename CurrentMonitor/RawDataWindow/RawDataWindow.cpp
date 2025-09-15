#include "RawDataWindow.h"
#include <QMutexLocker>
#include <QTextCursor>

RawDataWindow::RawDataWindow(QWidget* parent)
    : QWidget(parent)
{
    setWindowTitle("Raw Data Monitor");
    resize(600, 400);

    textEdit = new QPlainTextEdit(this);
    textEdit->setReadOnly(true);
    textEdit->setLineWrapMode(QPlainTextEdit::NoWrap);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(textEdit);
    setLayout(layout);

    // Таймер для обновления GUI раз в 50 мс
    connect(&updateTimer, &QTimer::timeout, this, &RawDataWindow::flushBuffer);
    updateTimer.start(50);
}

void RawDataWindow::appendReceivedData(const QByteArray& data)
{
    QString text = QString::fromUtf8(data);
    if (text.endsWith('\n'))
        text.chop(1); // убрать последний символ '\n'
    addToBuffer(QString("[RX] %1").arg(text));
}

void RawDataWindow::appendSentData(const QByteArray& data)
{
    QString text = QString::fromUtf8(data);
    if (text.endsWith('\n'))
        text.chop(1); // убрать последний символ '\n'
    addToBuffer(QString("[TX] %1").arg(text));
}

void RawDataWindow::addToBuffer(const QString& text)
{
    QMutexLocker locker(&bufferMutex);
    buffer.append(text);
    // ограничиваем буфер
    while (buffer.size() > maxLines)
        buffer.removeFirst();
}

void RawDataWindow::flushBuffer()
{
    QStringList tmp;
    {
        QMutexLocker locker(&bufferMutex);
        if (buffer.isEmpty())
            return;
        tmp = buffer;
        buffer.clear();
    }

    textEdit->moveCursor(QTextCursor::End);
    textEdit->insertPlainText(tmp.join("\n") + "\n");
    textEdit->verticalScrollBar()->setValue(textEdit->verticalScrollBar()->maximum());
}
