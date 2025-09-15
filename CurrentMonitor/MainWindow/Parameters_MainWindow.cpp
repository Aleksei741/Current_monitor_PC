#include "MainWindow.h"


QWidget* MainWindow::create_ParametersPanel(QWidget* parrent)
{
	QWidget* General = new QWidget(parrent);
	General->setContentsMargins(1, 1, 1, 1);     //Отступы

	QGridLayout* GridLayout = new QGridLayout(General);
	GridLayout->setContentsMargins(5, 5, 2, 2);
	GridLayout->setSpacing(5);

	//--------------------------------------------------------
	//Шапка
	QLabel* ch1Text = new QLabel("Канал 1");
	GridLayout->addWidget(ch1Text, 0, 2, Qt::AlignCenter);
	QLabel* ch2Text = new QLabel("Канал 2");
	GridLayout->addWidget(ch2Text, 0, 3, Qt::AlignCenter);
	QLabel* ch3Text = new QLabel("Канал 3");
	GridLayout->addWidget(ch3Text, 0, 4, Qt::AlignCenter);
	QLabel* ch4Text = new QLabel("Канал 4");
	GridLayout->addWidget(ch4Text, 0, 5, Qt::AlignCenter);
	//--------------------------------------------------------
	//Адрес
	QLabel* addressText = new QLabel("Адрес");
	GridLayout->addWidget(addressText, 1, 1, Qt::AlignCenter);

	for (int i = 0; i < 4; i++)
	{
		widgetAddress[i] = new QSpinBox();
		widgetAddress[i]->setRange(0, 255);
		widgetAddress[i]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
		widgetAddress[i]->setValue(0);
		GridLayout->addWidget(widgetAddress[i], 1, 2 + i, Qt::AlignVCenter);

		connect(widgetAddress[i], QOverload<int>::of(&QSpinBox::valueChanged), this, 
			[this, i](int val) 
			{
				emit UpdateParameters(i, CommandType::Address, val);
			});
	}
	//--------------------------------------------------------
	//R шунт
	QLabel* RShuntText = new QLabel("R шунта");
	GridLayout->addWidget(RShuntText, 2, 1, Qt::AlignCenter);

	for (int i = 0; i < 4; i++)
	{
		widgetRShunt[i] = new QDoubleSpinBox();
		widgetRShunt[i]->setRange(0.0, 1000.0);   // диапазон значений
		widgetRShunt[i]->setDecimals(3);          // количество знаков после запятой
		widgetRShunt[i]->setSingleStep(0.01);     // шаг изменения
		widgetRShunt[i]->setValue(0.040);         // стартовое значение
		GridLayout->addWidget(widgetRShunt[i], 2, 2 + i, Qt::AlignVCenter);

		connect(widgetRShunt[i], QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, 
			[this, i](double val) 
			{
				emit UpdateParameters(i, CommandType::Rshunt, val);
			});
	}
	//--------------------------------------------------------
	//Шаг измерения тока
	QLabel* currentLSBText = new QLabel("Шаг измерения тока");
	GridLayout->addWidget(currentLSBText, 3, 1, Qt::AlignCenter);

	for (int i = 0; i < 4; i++)
	{
		widgetCurrentLSB[i] = new QDoubleSpinBox();
		widgetCurrentLSB[i]->setRange(0.0, 1000.0);   // диапазон значений
		widgetCurrentLSB[i]->setDecimals(6);          // количество знаков после запятой
		widgetCurrentLSB[i]->setSingleStep(0.000001);     // шаг изменения
		widgetCurrentLSB[i]->setValue(0.00025);         // стартовое значение
		GridLayout->addWidget(widgetCurrentLSB[i], 3, 2 + i, Qt::AlignVCenter);

		connect(widgetCurrentLSB[i], QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, 
			[this, i](double val) 
			{
				emit UpdateParameters(i, CommandType::CurrentLSB, val);
			});
	}
	//--------------------------------------------------------
	//Выходной делитель
	QLabel* OutDividerText = new QLabel("Выходной коэффициент");
	GridLayout->addWidget(OutDividerText, 4, 1, Qt::AlignCenter);

	for (int i = 0; i < 4; i++)
	{
		widgetOutDivider[i] = new QSpinBox();
		widgetOutDivider[i]->setRange(1, 0xFFFFFF);
		widgetOutDivider[i]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
		widgetOutDivider[i]->setValue(1);
		GridLayout->addWidget(widgetOutDivider[i], 4, 2 + i, Qt::AlignVCenter);

		connect(widgetOutDivider[i], QOverload<int>::of(&QSpinBox::valueChanged), this,
			[this, i](int val)
			{
				emit UpdateParameters(i, CommandType::OutDivider, val);
			});
	}
	//--------------------------------------------------------
	//Размер скользящего окна
	QLabel* AVGWndText = new QLabel("Размер скользящего окна");
	GridLayout->addWidget(AVGWndText, 5, 1, Qt::AlignCenter);

	for (int i = 0; i < 4; i++)
	{
		widgetAWGWnd[i] = new QSpinBox();
		widgetAWGWnd[i]->setRange(1, 255);
		widgetAWGWnd[i]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
		widgetAWGWnd[i]->setValue(1);
		GridLayout->addWidget(widgetAWGWnd[i], 5, 2 + i, Qt::AlignVCenter);

		connect(widgetAWGWnd[i], QOverload<int>::of(&QSpinBox::valueChanged), this,
			[this, i](int val)
			{
				emit UpdateParameters(i, CommandType::AvgWnd, val);
			});
	}
	//--------------------------------------------------------
	//Размер скользящего окна
	QLabel* DownsampleText = new QLabel("downsample");
	GridLayout->addWidget(DownsampleText, 6, 1, Qt::AlignCenter);

	widgetDownsample = new QSpinBox();
	widgetDownsample->setRange(1, 0xFFFFFF);
	widgetDownsample->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
	widgetDownsample->setValue(1);
	GridLayout->addWidget(widgetDownsample, 6, 2, 1, 4, Qt::AlignVCenter);

	connect(widgetDownsample, QOverload<int>::of(&QSpinBox::valueChanged), this, 
		[this](int val) 
		{
			emit UpdateParameters(0, CommandType::Downsample, val);
		});
	//--------------------------------------------------------

	GridLayout->setColumnStretch(2, 1);
	GridLayout->setColumnStretch(3, 1);
	GridLayout->setColumnStretch(4, 1);
	GridLayout->setColumnStretch(5, 1);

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
void MainWindow::GetParameters(int channel, CommandType type, QVariant value)
{
	switch (type)
	{
	case CommandType::Address:
		if (channel >= 0 && channel < 4)
		{
			widgetAddress[channel]->blockSignals(true);
			widgetAddress[channel]->setValue(value.toInt());
			widgetAddress[channel]->blockSignals(false);
		}
		break;

	case CommandType::Rshunt:
		if (channel >= 0 && channel < 4)
		{
			widgetRShunt[channel]->blockSignals(true);
			widgetRShunt[channel]->setValue(value.toDouble());
			widgetRShunt[channel]->blockSignals(false);
		}
		break;

	case CommandType::CurrentLSB:
		if (channel >= 0 && channel < 4)
		{
			widgetCurrentLSB[channel]->blockSignals(true);
			widgetCurrentLSB[channel]->setValue(value.toDouble());
			widgetCurrentLSB[channel]->blockSignals(false);
		}
		break;

	case CommandType::OutDivider:
		if (channel >= 0 && channel < 4)
		{
			widgetOutDivider[channel]->blockSignals(true);
			widgetOutDivider[channel]->setValue(value.toInt());
			widgetOutDivider[channel]->blockSignals(false);
		}
		break;

	case CommandType::AvgWnd:
		if (channel >= 0 && channel < 4)
		{
			widgetAWGWnd[channel]->blockSignals(true);
			widgetAWGWnd[channel]->setValue(value.toInt());
			widgetAWGWnd[channel]->blockSignals(false);
		}
		break;

	case CommandType::Downsample:
		widgetDownsample->blockSignals(true);
		widgetDownsample->setValue(value.toInt());
		widgetDownsample->blockSignals(false);
		break;

	default:
		// Unknown — ничего не делаем
		break;
	}
}