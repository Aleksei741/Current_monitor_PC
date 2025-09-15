#include "CsvLogger.h"
#include <QTextStream>

CsvLogger::CsvLogger(QObject* parent)
    : QObject(parent)
{
	timer = new QTimer(this);
    timer->setInterval(1000); // раз в секунду
    connect(timer, &QTimer::timeout, this, &CsvLogger::flushToFile);
}
//------------------------------------------------------------------------------
CsvLogger::~CsvLogger()
{
    timer->stop();
    flushToFile();
    if (file.isOpen())
        file.close();
}
//------------------------------------------------------------------------------
void CsvLogger::flushToFile()
{
    if (!loggingEnabled || !file.isOpen() || pendingLines.isEmpty())
        return;

    QTextStream out(&file);
#if QT_VERSION < QT_VERSION_CHECK(6,0,0)
    out.setCodec("UTF-8");
#else
    out.setEncoding(QStringConverter::Utf8);
#endif

    for (const QString& line : pendingLines)
        out << line << "\n";

    out.flush();
    pendingLines.clear();
}
//------------------------------------------------------------------------------
void CsvLogger::reopenFile()
{
    if (file.isOpen())
        file.close();

    if (filePath.isEmpty())
        return;

    file.setFileName(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text))
        return;

    QTextStream out(&file);
#if QT_VERSION < QT_VERSION_CHECK(6,0,0)
    out.setCodec("UTF-8");
#else
    out.setEncoding(QStringConverter::Utf8);
#endif

    // Заголовок только если файл пустой
    if (file.size() == 0)
    {
        out << "Timestamp";
        // Делаем 4 канала, если больше — подгоним по входу
        for (int i = 1; i <= 4; ++i)
            out << ";Channel" << i;
        out << "\n";
        out.flush();
    }
}
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
//public Slots
//------------------------------------------------------------------------------
void CsvLogger::slotSample(float timestamp, const QVector<double>& values)
{
	if (!loggingEnabled)
		return;

    QString line = QString::number(timestamp, 'f', 3);

    for (double v : values)
        line += ";" + QString::number(v, 'f', 6);

    pendingLines.append(line);
}
//------------------------------------------------------------------------------
void CsvLogger::slotSetFilePath(const QString& path)
{
    filePath = path;
    reopenFile();
}
//------------------------------------------------------------------------------
void CsvLogger::slotSetLoggingEnabled(bool enabled)
{
    loggingEnabled = enabled;
    if (loggingEnabled)
    {
        reopenFile();
        timer->start();
    }
    else
    {
        timer->stop();
        if (file.isOpen())
            file.close();
    }
}
//------------------------------------------------------------------------------
