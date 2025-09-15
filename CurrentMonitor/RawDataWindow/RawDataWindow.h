#pragma once
#include <QWidget>
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QScrollBar>
#include <QMutex>
#include <QTimer>

class RawDataWindow : public QWidget
{
    Q_OBJECT
public:
    explicit RawDataWindow(QWidget* parent = nullptr);

public slots:
    void appendReceivedData(const QByteArray& data);
    void appendSentData(const QByteArray& data);

private:
    QPlainTextEdit* textEdit;
    QTimer updateTimer;
    QStringList buffer;
    const int maxLines = 1000;
    QMutex bufferMutex;

    void addToBuffer(const QString& text);
    void flushBuffer();
};