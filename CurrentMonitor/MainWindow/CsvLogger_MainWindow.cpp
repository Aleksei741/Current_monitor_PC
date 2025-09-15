#include "MainWindow.h"
#include <QMenu>
#include <QMenuBar>
#include <QFileDialog>

//-----------------------------------------------------------------------------------
void MainWindow::create_LoggingMenu(QWidget* tab)
{
    QMenu* loggingMenu = menuBar()->addMenu(tr("&Логирование"));

    // --- Пункт "Выбрать файл..."
    QAction* selectFileAction = new QAction(tr("Выбрать файл..."), this);
    loggingMenu->addAction(selectFileAction);

    connect(selectFileAction, &QAction::triggered, this, [this]() {
        QString path = QFileDialog::getSaveFileName(
            this,
            tr("Выбор CSV файла"),
            QString(),
            tr("CSV Files (*.csv)")
        );
        if (!path.isEmpty())
            emit setLogFilePath(path);   // пробрасываем в CsvLogger
        });

    // --- Пункт "Запись в файл"
    QAction* loggingEnableAction = new QAction(tr("Запись в файл"), this);
    loggingEnableAction->setCheckable(true);
    loggingMenu->addAction(loggingEnableAction);

    connect(loggingEnableAction, &QAction::toggled, this, [this](bool checked) {
        emit setLoggingEnabled(checked); // пробрасываем в CsvLogger
        });
}
//-----------------------------------------------------------------------------------