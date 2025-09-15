#include "MainWindow.h"

QWidget* MainWindow::create_CurrentPanel(QWidget* parrent)
{
	QWidget* General = new QWidget(parrent);
	General->setContentsMargins(1, 1, 1, 1);     //Отступы

	QGridLayout *GridLayout = new QGridLayout(General);
	GridLayout->setContentsMargins(5, 5, 2, 2);
	GridLayout->setSpacing(5);

	QLabel* timestampText = new QLabel("Таймер");
	GridLayout->addWidget(timestampText, 0, 1, 1, 2, Qt::AlignCenter);

	timestampValue = new QLineEdit();
	timestampValue->setReadOnly(true);
	timestampValue->setMinimumWidth(50);
	timestampValue->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
	GridLayout->addWidget(timestampValue, 0, 3, 1, 2, Qt::AlignVCenter);

	QLabel* cnannel1Text = new QLabel("Канал 1");
	GridLayout->addWidget(cnannel1Text, 1, 1, Qt::AlignCenter);

	channelValue[0] = new QLineEdit();
	channelValue[0]->setReadOnly(true);
	channelValue[0]->setMinimumWidth(50);
	channelValue[0]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
	GridLayout->addWidget(channelValue[0], 1, 2, Qt::AlignVCenter);

	QLabel* cnannel2Text = new QLabel("Канал 2");
	GridLayout->addWidget(cnannel2Text, 1, 3, Qt::AlignCenter);

	channelValue[1] = new QLineEdit();
	channelValue[1]->setReadOnly(true);
	channelValue[1]->setMinimumWidth(50);
	channelValue[1]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
	GridLayout->addWidget(channelValue[1], 1, 4, Qt::AlignVCenter);

	QLabel* cnannel3Text = new QLabel("Канал 3");
	GridLayout->addWidget(cnannel3Text, 2, 1, Qt::AlignCenter);

	channelValue[2] = new QLineEdit();
	channelValue[2]->setReadOnly(true);
	channelValue[2]->setMinimumWidth(50);
	channelValue[2]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
	GridLayout->addWidget(channelValue[2], 2, 2, Qt::AlignVCenter);

	QLabel* cnannel4Text = new QLabel("Канал 4");
	GridLayout->addWidget(cnannel4Text, 2, 3, Qt::AlignCenter);

	channelValue[3] = new QLineEdit();
	channelValue[3]->setReadOnly(true);
	channelValue[3]->setMinimumWidth(50);
	channelValue[3]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
	GridLayout->addWidget(channelValue[3], 2, 4, Qt::AlignVCenter);

	GridLayout->setColumnStretch(2, 1);
	GridLayout->setColumnStretch(4, 1);

	//Настраиваем ширину крайних столцов сайзера чтоб элементы не прилегали к краю
	GridLayout->setColumnMinimumWidth(0, 5);
	GridLayout->setColumnMinimumWidth(5, 5);

	General->update();

	return General;
}
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
//Slots
//------------------------------------------------------------------------------
void MainWindow::UpdateTimestamp(float timestamp)
{
	QString text = QString("%1 сек").arg(QString::number(timestamp, 'f', 3));
	timestampValue->setText(text);
}
//------------------------------------------------------------------------------
void MainWindow::UpdateCurrentValue(int channel, double value)
{
	if (channel >= 4) return;
	QString text = QString("%1").arg(QString::number(value, 'd', 0));
	channelValue[channel]->setText(text);
}