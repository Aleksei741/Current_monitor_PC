#include "MainWindow.h"
void MainWindow::create_RawDataWindow(QWidget* tab)
{
	rawDataWindow = new RawDataWindow(tab);
	rawDataWindow->setWindowFlags(Qt::Dialog);
	rawDataWindow->hide();

	QMenu* viewMenu = menuBar()->addMenu(tr("&Вид"));
	QAction* rawDataAction = new QAction(tr("Сырые данные"), this);
	//rawDataAction->setCheckable(true);
	viewMenu->addAction(rawDataAction);

	connect(rawDataAction, &QAction::triggered, this, [this]() 
		{
			if (rawDataWindow)
				rawDataWindow->show();  // покажет диалог
		});

	//connect(rawDataAction, &QAction::toggled, this, &MainWindow::toggleRawDataWindow);
	connect(this, &MainWindow::sigRawDataReceived, rawDataWindow, &RawDataWindow::appendReceivedData);
	connect(this, &MainWindow::sigRawDataSent, rawDataWindow, &RawDataWindow::appendSentData);
}
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
//Slots
//------------------------------------------------------------------------------
// переключение окна RawData
void MainWindow::toggleRawDataWindow(bool checked)
{
	if (!rawDataWindow) return;

	if (checked)
		rawDataWindow->show();
	else
		rawDataWindow->hide();
}

// промежуточный слот для пересылки принятых данных
void MainWindow::onRawDataReceived(const QByteArray& data)
{
	emit sigRawDataReceived(data);
}

// промежуточный слот для пересылки отправленных данных
void MainWindow::onRawDataSent(const QByteArray& data)
{
	emit sigRawDataSent(data);
}