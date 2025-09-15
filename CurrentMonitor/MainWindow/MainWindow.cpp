#include "MainWindow.h"
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Токовый монитор");
    setWindowIcon(QIcon(":/img/icon.png"));

    create_LoggingMenu(this);
    create_RawDataWindow(this);

    // Центральный виджет
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout* layerGeneral = new QVBoxLayout(central);

    //-----------------------------------------------------------------------------------
    //Поле COM Port
    QWidget* com_port = create_ComPortPanelPanel(central);
    layerGeneral->addWidget(com_port);
    //-----------------------------------------------------------------------------------    
    //Разделитель
    QFrame* line_com_port = new QFrame(central);
    line_com_port->setFrameShape(QFrame::HLine);
    line_com_port->setFrameShadow(QFrame::Sunken);
    layerGeneral->addWidget(line_com_port);
    //-----------------------------------------------------------------------------------
    //Поле Current value
    QWidget* current_value = create_CurrentPanel(central);
    layerGeneral->addWidget(current_value);
    //-----------------------------------------------------------------------------------    
    //Разделитель
    QFrame* line_current_value = new QFrame(central);
    line_current_value->setFrameShape(QFrame::HLine);
    line_current_value->setFrameShadow(QFrame::Sunken);
    layerGeneral->addWidget(line_current_value);
    //-----------------------------------------------------------------------------------
    QWidget* param_value = create_ParametersPanel(central);
    layerGeneral->addWidget(param_value);
    //-----------------------------------------------------------------------------------
    central->setLayout(layerGeneral);

    show();
}
//------------------------------------------------------------------------------
MainWindow::~MainWindow() {}