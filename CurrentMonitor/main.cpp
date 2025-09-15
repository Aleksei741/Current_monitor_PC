#include "main.h"

#include <QObject>
#include <QThread>
#include <QApplication>

#include "MainWindow.h"
#include "SerialManager.h"
#include "CurrentMonitor.h"
#include "CsvLogger.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    // ===== Создаём потоки =====
    QThread* serialThread = new QThread;
    QThread* monitorThread = new QThread;
    QThread* loggerThread = new QThread;

    // ===== Создаём объекты =====
    SerialManager* serial = new SerialManager();
    CurrentMonitor* current_mon = new CurrentMonitor();
    CsvLogger* csvLogger = new CsvLogger();

    // Переносим объекты в свои потоки
    serial->moveToThread(serialThread);
    current_mon->moveToThread(monitorThread);
    csvLogger->moveToThread(loggerThread);

    // Автоматическое удаление объектов при завершении потоков
    QObject::connect(serialThread, &QThread::finished, serial, &QObject::deleteLater);
    QObject::connect(monitorThread, &QThread::finished, current_mon, &QObject::deleteLater);
    QObject::connect(loggerThread, &QThread::finished, csvLogger, &QObject::deleteLater);

    // Запускаем потоки
    serialThread->start();
    monitorThread->start();
    loggerThread->start();

    // ===== Создаём главное окно =====
    MainWindow w(nullptr);

    // ===== Соединяем MainWindow <-> SerialManager (GUI -> Serial) =====
    QObject::connect(&w, &MainWindow::requestAvailableComPort,
        serial, &SerialManager::requestAvailableComPort);
    QObject::connect(&w, &MainWindow::ConnectComPort,
        serial, &SerialManager::connectComPort);
    QObject::connect(&w, &MainWindow::DisconnectComPort,
        serial, &SerialManager::disconnectComPort);

    // ===== Соединяем SerialManager -> GUI =====
    QObject::connect(serial, &SerialManager::AvailableComPort,
        &w, &MainWindow::AvailableComPort);
    QObject::connect(serial, &SerialManager::connectionStatusChanged,
        &w, &MainWindow::statuComPort);

    // ===== Соединяем CurrentMonitor -> GUI =====
    QObject::connect(current_mon, &CurrentMonitor::UpdatedTimerValueGUI,
        &w, &MainWindow::UpdateTimestamp);
    QObject::connect(current_mon, &CurrentMonitor::UpdatedCurrentValueGUI,
        &w, &MainWindow::UpdateCurrentValue);
    QObject::connect(current_mon, &CurrentMonitor::rawDataReceivedGUI,
        &w, &MainWindow::onRawDataReceived);
    QObject::connect(current_mon, &CurrentMonitor::rawDataSentGUI,
        &w, &MainWindow::onRawDataSent);
    QObject::connect(current_mon, &CurrentMonitor::UpdatedParametersGUI,
        &w, &MainWindow::GetParameters);

    // ===== Соединяем GUI -> CurrentMonitor (через сигналы) =====
    QObject::connect(&w, &MainWindow::UpdateParameters,
        current_mon, &CurrentMonitor::updateParameterFromGui);

    // ===== Соединяем SerialManager -> CurrentMonitor =====
    QObject::connect(serial, &SerialManager::dataReceived,
        current_mon, &CurrentMonitor::ParsingData);
    QObject::connect(serial, &SerialManager::connectionStatusChanged,
        current_mon, &CurrentMonitor::statusConnection);

    // ===== Соединяем CurrentMonitor -> SerialManager =====
    QObject::connect(current_mon, &CurrentMonitor::sendCommand,
        serial, &SerialManager::sendData);

    // ===== Соединяем CurrentMonitor -> csvLogger =====
    QObject::connect(current_mon, &CurrentMonitor::dataForLogging,
        csvLogger, &CsvLogger::slotSample);

    // ===== Соединяем GUI -> csvLogger =====
    QObject::connect(&w, &MainWindow::setLogFilePath,
        csvLogger, &CsvLogger::slotSetFilePath);
    QObject::connect(&w, &MainWindow::setLoggingEnabled,
        csvLogger, &CsvLogger::slotSetLoggingEnabled);

    // Запрос COM портов
    QMetaObject::invokeMethod(serial, "requestAvailableComPort", Qt::QueuedConnection);

    w.show();

    int ret = app.exec();

    // ===== Завершение потоков =====
    serialThread->quit();
    monitorThread->quit();
    loggerThread->quit();
    serialThread->wait();
    monitorThread->wait();
    loggerThread->wait();
    delete serialThread;
    delete monitorThread;
    delete loggerThread;

    return ret;
}