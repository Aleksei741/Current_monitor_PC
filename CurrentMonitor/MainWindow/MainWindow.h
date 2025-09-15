#pragma once
//include Основные
#include <QWidget>
#include <QApplication>
#include <QMenu>
#include <QMainWindow>
#include <QMenuBar>

//include Сайзеры
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QScrollArea>

//include Элементы окна
#include <QLabel>
#include <QPushButton>
#include <QTabWidget>
#include <QCheckBox>
#include <QComboBox>
#include <QSpinBox>
#include <QLineEdit>
#include <QColor>
#include <QProgressBar>

#include <QFont>
#include <QVariant>

#include "RawDataWindow.h"
#include "Definition.h"

class MainWindow : public QMainWindow
{
	Q_OBJECT

public:
	MainWindow(QWidget* parent = nullptr);
	~MainWindow();
//----------------------------------------
//CsvLogger
private:
	void create_LoggingMenu(QWidget* tab);

signals:
	void setLogFilePath(const QString& path);
	void setLoggingEnabled(bool enabled);
//----------------------------------------
//log
private:
	void create_RawDataWindow(QWidget* tab);
	RawDataWindow* rawDataWindow = nullptr;
signals:
	void sigRawDataReceived(const QByteArray& data);
	void sigRawDataSent(const QByteArray& data);
private slots:
	void toggleRawDataWindow(bool checked);
public slots:
	void onRawDataReceived(const QByteArray& data);
	void onRawDataSent(const QByteArray& data);
//----------------------------------------
//Com port
private:
	bool statusConnectionComPort = false;
	QComboBox* comboBoxComPort;
	QPushButton* buttonConnect;
	QWidget* create_ComPortPanelPanel(QWidget* tab);
signals:
	void requestAvailableComPort();
	void ConnectComPort(QString ComPort);
	void DisconnectComPort();
public slots:
	void AvailableComPort(const QStringList &ListComPort);
	void statuComPort(bool isOpen);
//----------------------------------------
//Current
private:
	QLineEdit* timestampValue;
	QLineEdit* channelValue[4];
	QWidget* create_CurrentPanel(QWidget* parrent);
public slots:
	void UpdateTimestamp(float timestamp);
	void UpdateCurrentValue(int channel, double value);
//----------------------------------------
//Parameters
private:
	QSpinBox* widgetAddress[4];
	QDoubleSpinBox* widgetRShunt[4];
	QDoubleSpinBox* widgetCurrentLSB[4];
	QSpinBox* widgetOutDivider[4];
	QSpinBox* widgetAWGWnd[4];
	QSpinBox* widgetDownsample;
	QWidget* create_ParametersPanel(QWidget* parrent);
signals:
	void UpdateParameters(int channel, CommandType type, QVariant value);
public slots:
	void GetParameters(int channel, CommandType type, QVariant value);
};