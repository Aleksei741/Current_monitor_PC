#pragma once
#include <QObject>
#include <QVariant>   
#include <QTimer>
#include <QElapsedTimer>

#include "Definition.h"

#define INA226_COUNT 4

class CurrentMonitor : public QObject
{
    struct Parameters
    {
        QVector<quint8> INA226_Addr;         // Адреса INA226
        QVector<double> Rshunt_INA226;        // Сопротивление шунта
        QVector<double> Current_LSB_INA226;   // Current LSB
        QVector<quint32> OutDivider;         // Делители выхода
        quint32 dataDownsampleFactor;        // Фактор даунсемплинга
        QVector<quint8> avgWindowSize;       // Размер окна усреднения

        Parameters(int count = INA226_COUNT)
            : INA226_Addr(count),
            Rshunt_INA226(count),
            Current_LSB_INA226(count),
            OutDivider(count),
            avgWindowSize(count),
            dataDownsampleFactor(1)
        {
        }
    }param;    

    struct ParameterFlags
    {
        bool address{ false };
        bool rshunt{ false };
        bool currentLSB{ false };
        bool outDivider{ false };
        bool avgWnd{ false };
        bool downsample{ false };
    }pendingFlags, firstConnectionFlags;

    Q_OBJECT

public:
    explicit CurrentMonitor(QObject* parent = nullptr);
    ~CurrentMonitor();

signals:
    void UpdatedParametersGUI(int channel, CommandType type, QVariant value);
    void UpdatedTimerValueGUI(float timestamp);
    void UpdatedCurrentValueGUI(int channel, double value);
    void sendCommand(const QByteArray& data);
    void rawDataReceivedGUI(const QByteArray& data);
    void rawDataSentGUI(const QByteArray& data);
    void dataForLogging(float timestamp, const QVector<double>& values);

public slots:
    void ParsingData(const QByteArray& data);
    void updateParameterFromGui(int channel, CommandType type, QVariant value);
    void statusConnection(bool isOpen);

private:
    CommandType parseCommand(const QString& cmd);
    void requestParameter(CommandType type);
    void setParameterValues(CommandType type);

    QByteArray m_buffer;          // буфер для накопления данных
    QString m_keyword;            // keyword из строки
    QVector<float> m_values;      // массив для чисел
    QTimer* param_timer;
	bool statusConnectionComPort = false;
    QElapsedTimer lastParameterUpdate;

private slots:
    void sendQueuedParameters();
};
