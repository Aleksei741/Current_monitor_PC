#pragma once
#include <QObject>
#include <QSerialPort>
#include <QSerialPortInfo>

#include <QObject>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QTimer>

class SerialManager : public QObject
{
    Q_OBJECT
public:
    explicit SerialManager(QObject* parent = nullptr);
    ~SerialManager();

    QStringList availablePorts() const;

public slots:
    void requestAvailableComPort();
    void connectComPort(QString ComPort);
    void disconnectComPort();
    void sendData(const QByteArray& data);    

signals:
    void AvailableComPort(const QStringList &list);
    void dataReceived(const QByteArray& data);
    void connectionStatusChanged(bool isOpen);

private slots:
    void handleReadyRead();
    void handleError(QSerialPort::SerialPortError error);

private:
    void checkConnection();
    bool openPort(const QString& portName);

    void closePort();

    QSerialPort m_serial;
    QTimer* m_timer;
};

