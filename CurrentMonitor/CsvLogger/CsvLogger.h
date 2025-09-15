#pragma once
#include <QObject>
#include <QFile>
#include <QTimer>
#include <QVector>
#include <QStringList>

class CsvLogger : public QObject
{
    Q_OBJECT
public:
    explicit CsvLogger(QObject* parent = nullptr);
    ~CsvLogger();

public slots:
    void slotSample(float timestamp, const QVector<double>& values);  // один слот для записи сэмпла
    void slotSetFilePath(const QString& path);
    void slotSetLoggingEnabled(bool enabled);

private slots:
    void flushToFile();

private:
    void reopenFile();

    QString filePath;
    QFile file;
    QTimer *timer;
    bool loggingEnabled = false;

    QStringList pendingLines;   // буфер для строк
};
