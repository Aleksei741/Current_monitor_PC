#include "SerialManager.h"
#include <QDebug>

SerialManager::SerialManager(QObject* parent)
    : QObject(parent),
    m_timer(new QTimer(this))
{
    connect(&m_serial, &QSerialPort::readyRead, this, &SerialManager::handleReadyRead);
    connect(&m_serial, &QSerialPort::errorOccurred, this, &SerialManager::handleError);

    // Таймер на проверку состояния подключения
    connect(m_timer, &QTimer::timeout, this, &SerialManager::checkConnection);
    m_timer->start(1000); // каждую секунду
}
//------------------------------------------------------------------------------
SerialManager::~SerialManager()
{
    closePort();
}
//------------------------------------------------------------------------------
QStringList SerialManager::availablePorts() const
{
    QStringList ports;
    for (const QSerialPortInfo& info : QSerialPortInfo::availablePorts())
        ports << info.portName();
    return ports;
}
//------------------------------------------------------------------------------
bool SerialManager::openPort(const QString& portName)
{
    if (m_serial.isOpen())
        m_serial.close();

    m_serial.setPortName(portName);

    // Жёстко заданные параметры
    m_serial.setBaudRate(QSerialPort::Baud9600);
    m_serial.setDataBits(QSerialPort::Data8);
    m_serial.setParity(QSerialPort::NoParity);
    m_serial.setStopBits(QSerialPort::OneStop);
    m_serial.setFlowControl(QSerialPort::NoFlowControl);

    if (!m_serial.open(QIODevice::ReadWrite)) 
    {
        return false;
    }

    return true;
}
//------------------------------------------------------------------------------
void SerialManager::closePort()
{
    if (m_serial.isOpen())
        m_serial.close();
}
//------------------------------------------------------------------------------
void SerialManager::checkConnection()
{
    emit connectionStatusChanged(m_serial.isOpen());
}
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
//private Slots
//------------------------------------------------------------------------------
void SerialManager::handleReadyRead()
{
    QByteArray data = m_serial.readAll();
    if (!data.isEmpty())
        emit dataReceived(data);
}
//------------------------------------------------------------------------------
void SerialManager::handleError(QSerialPort::SerialPortError error)
{
    if (error == QSerialPort::NoError)
        return;
    else
        closePort();

    emit connectionStatusChanged(m_serial.isOpen());
}
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
//Slots
//------------------------------------------------------------------------------
void SerialManager::requestAvailableComPort()
{
    QStringList list = availablePorts();
    emit AvailableComPort(list);
}
//------------------------------------------------------------------------------
void SerialManager::connectComPort(QString ComPort)
{
    closePort();

    if (!ComPort.isEmpty())
       openPort(ComPort);        

    emit connectionStatusChanged(m_serial.isOpen());
}
//------------------------------------------------------------------------------
void SerialManager::disconnectComPort()
{
    closePort();

    emit connectionStatusChanged(m_serial.isOpen());
}
//------------------------------------------------------------------------------
void SerialManager::sendData(const QByteArray& data)
{
    if (m_serial.isOpen())
    {
        qint64 bytesWritten = m_serial.write(data);
    }
}