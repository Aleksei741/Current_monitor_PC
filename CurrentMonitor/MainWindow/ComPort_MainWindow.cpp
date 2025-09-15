#include "MainWindow.h"

QWidget* MainWindow::create_ComPortPanelPanel(QWidget* parrent)
{
	QWidget* General = new QWidget(parrent);
	General->setContentsMargins(1, 1, 1, 1);     //Отступы

	QHBoxLayout* layerComPort = new QHBoxLayout(General);

	QLabel* QLabelComPort = new QLabel("COM");
	QLabelComPort->setFixedSize(30, 25);
	layerComPort->addWidget(QLabelComPort);

	comboBoxComPort = new QComboBox();
	layerComPort->addWidget(comboBoxComPort, 1);

	buttonConnect = new QPushButton("Подключить");
	buttonConnect->setFixedSize(80, 22);
	layerComPort->addWidget(buttonConnect, 0);

	QPushButton* buttonRefresh = new QPushButton("Обновить");
	buttonRefresh->setFixedSize(80, 22);
	layerComPort->addWidget(buttonRefresh, 0);

	connect(buttonConnect, &QPushButton::clicked, this, [this]() 
		{
			if (statusConnectionComPort)
			{
				DisconnectComPort();
			}
			else
			{
				QString selectedPort = comboBoxComPort->currentText();
				emit ConnectComPort(selectedPort);
			}
		});

	connect(buttonRefresh, &QPushButton::clicked, this, [this]() 
		{
			emit requestAvailableComPort();
		});

	General->update();

	return General;
}
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
//Slots
//------------------------------------------------------------------------------
void MainWindow::AvailableComPort(const QStringList& ListComPort)
{
	// Сохраняем текущий выбранный порт
	QString currentPort = comboBoxComPort->currentText();

	// Очищаем comboBox
	comboBoxComPort->clear();

	// Добавляем новые порты
	comboBoxComPort->addItems(ListComPort);

	// Если текущий порт есть в списке, выбираем его
	int index = comboBoxComPort->findText(currentPort);
	if (index != -1)
		comboBoxComPort->setCurrentIndex(index);
	else
		comboBoxComPort->setCurrentIndex(-1); // оставляем пустым
}
//------------------------------------------------------------------------------
void MainWindow::statuComPort(bool isOpen)
{
	if (!buttonConnect)
		return;

	if (isOpen) 
	{
		buttonConnect->setText("Отключить");
		buttonConnect->setStyleSheet("background-color: green; color: white;");
		statusConnectionComPort = true;
	}
	else 
	{
		buttonConnect->setText("Подключить");
		buttonConnect->setStyleSheet("background-color: red; color: white;");
		statusConnectionComPort = false;
	}
}
