#include "CurrentMonitor.h"
#include <QRegularExpression>
#include <QVariant>   
//------------------------------------------------------------------------------
CurrentMonitor::CurrentMonitor(QObject* parent)
    : QObject(parent)
{
	firstConnectionFlags.address = true;
	firstConnectionFlags.rshunt = true;
	firstConnectionFlags.currentLSB = true;
	firstConnectionFlags.outDivider = true;
	firstConnectionFlags.avgWnd = true;
	firstConnectionFlags.downsample = true;


    param_timer = new QTimer(this);
    connect(param_timer, &QTimer::timeout, this, &CurrentMonitor::sendQueuedParameters);
    param_timer->start(100); // опрашивать каждые 100 мс
}
//------------------------------------------------------------------------------
CurrentMonitor::~CurrentMonitor()
{
}
//------------------------------------------------------------------------------
// Определяем команду по строке
CommandType CurrentMonitor::parseCommand(const QString& cmd)
{
    if (cmd.compare("address", Qt::CaseInsensitive) == 0)
        return CommandType::Address;
    if (cmd.compare("rshunt", Qt::CaseInsensitive) == 0)
        return CommandType::Rshunt;
    if (cmd.compare("current_lsb", Qt::CaseInsensitive) == 0)
        return CommandType::CurrentLSB;
    if (cmd.compare("out_didvider", Qt::CaseInsensitive) == 0)
        return CommandType::OutDivider;
    if (cmd.compare("downsample", Qt::CaseInsensitive) == 0)
        return CommandType::Downsample;
    if (cmd.compare("avg_wnd", Qt::CaseInsensitive) == 0)
        return CommandType::AvgWnd;

    return CommandType::CurrentData;
}
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
void CurrentMonitor::requestParameter(CommandType type)
{
    QString paramName;
    switch (type)
    {
    case CommandType::Address:    paramName = "address"; break;
    case CommandType::Rshunt:     paramName = "rshunt"; break;
    case CommandType::CurrentLSB: paramName = "current_lsb"; break;
    case CommandType::OutDivider: paramName = "out_didvider"; break;
    case CommandType::AvgWnd:     paramName = "avg_wnd"; break;
    case CommandType::Downsample: paramName = "downsample"; break;
    default: return;
    }

    paramName += '\n';  // добавляем символ конца строки

    emit rawDataSentGUI(paramName.toUtf8());
    emit sendCommand(paramName.toUtf8());
}
//------------------------------------------------------------------------------
void CurrentMonitor::setParameterValues(CommandType type)
{
    QString cmdStr;
    switch (type)
    {
    case CommandType::Address:
        cmdStr = QStringList({
            "address",
            QString::number(param.INA226_Addr[0]),
            QString::number(param.INA226_Addr[1]),
            QString::number(param.INA226_Addr[2]),
            QString::number(param.INA226_Addr[3])
            }).join(" ");
        break;

    case CommandType::Rshunt:
        cmdStr = QStringList({
            "rshunt",
            QString::number(param.Rshunt_INA226[0], 'f', 3),
            QString::number(param.Rshunt_INA226[1], 'f', 3),
            QString::number(param.Rshunt_INA226[2], 'f', 3),
            QString::number(param.Rshunt_INA226[3], 'f', 3)
            }).join(" ");
        break;

    case CommandType::CurrentLSB:
        cmdStr = QStringList({
            "current_lsb",
            QString::number(param.Current_LSB_INA226[0], 'f', 6),
            QString::number(param.Current_LSB_INA226[1], 'f', 6),
            QString::number(param.Current_LSB_INA226[2], 'f', 6),
            QString::number(param.Current_LSB_INA226[3], 'f', 6)
            }).join(" ");
        break;

    case CommandType::OutDivider:
        cmdStr = QStringList({
            "out_didvider",
            QString::number(param.OutDivider[0]),
            QString::number(param.OutDivider[1]),
            QString::number(param.OutDivider[2]),
            QString::number(param.OutDivider[3])
            }).join(" ");
        break;

    case CommandType::AvgWnd:
        cmdStr = QStringList({
            "avg_wnd",
            QString::number(param.avgWindowSize[0]),
            QString::number(param.avgWindowSize[1]),
            QString::number(param.avgWindowSize[2]),
            QString::number(param.avgWindowSize[3])
            }).join(" ");
        break;

    case CommandType::Downsample:
        cmdStr = QStringList({
            "downsample",
            QString::number(param.dataDownsampleFactor)
            }).join(" ");
        break;

    default: return;
    }

    cmdStr += '\n';  // добавляем символ конца строки

    emit rawDataSentGUI(cmdStr.toUtf8());
    emit sendCommand(cmdStr.toUtf8());
}
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
//private Slots
//------------------------------------------------------------------------------
void CurrentMonitor::sendQueuedParameters()
{
    if (!statusConnectionComPort)
        return;

    // Проверяем, что прошло >= 1.5 секунды с последнего обновления
    if (lastParameterUpdate.isValid() && lastParameterUpdate.elapsed() < 1500)
        return;

    if (pendingFlags.address)
    {
        setParameterValues(CommandType::Address);
        pendingFlags.address = false;
    }
    else if (firstConnectionFlags.address)
    {
        requestParameter(CommandType::Address);
    }
    else if (pendingFlags.rshunt)
    {
        setParameterValues(CommandType::Rshunt);
        pendingFlags.rshunt = false;
    }
    else if (firstConnectionFlags.rshunt)
    {
        requestParameter(CommandType::Rshunt);
    }
    else if (pendingFlags.currentLSB)
    {
        setParameterValues(CommandType::CurrentLSB);
        pendingFlags.currentLSB = false;
    }
    else if (firstConnectionFlags.currentLSB)
    {
        requestParameter(CommandType::CurrentLSB);
    }
    else if (pendingFlags.outDivider)
    {
        setParameterValues(CommandType::OutDivider);
        pendingFlags.outDivider = false;
    }
    else if (firstConnectionFlags.outDivider)
    {
        requestParameter(CommandType::OutDivider);
    }
    else if (pendingFlags.avgWnd)
    {
        setParameterValues(CommandType::AvgWnd);
        pendingFlags.avgWnd = false;
    }
    else if (firstConnectionFlags.avgWnd)
    {
        requestParameter(CommandType::AvgWnd);
    }
    else if (pendingFlags.downsample)
    {
        setParameterValues(CommandType::Downsample);
        pendingFlags.downsample = false;
    }
    else if (firstConnectionFlags.downsample)
    {
        requestParameter(CommandType::Downsample);
    }
}
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
//public Slots
//------------------------------------------------------------------------------
void CurrentMonitor::ParsingData(const QByteArray& data)
{
    m_buffer.append(data);

    while (true)
    {
        int index = m_buffer.indexOf('\n');
        if (index == -1)
            break;

        QByteArray lineData = m_buffer.left(index);
        m_buffer.remove(0, index + 1);

        emit rawDataReceivedGUI(lineData);

        QString line = QString::fromUtf8(lineData).trimmed();
        if (line.isEmpty())
            continue;

        QStringList parts = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
        if (parts.isEmpty())
            continue;

        CommandType cmdType = parseCommand(parts[0]);

        switch (cmdType)
        {
        case CommandType::Downsample:
            if (parts.size() == 2)
            {
                bool ok = false;
                quint32 value = parts[1].toUInt(&ok);
                if (!ok) break;

                // Первый раз — обновляем param и GUI
                if (firstConnectionFlags.downsample)
                {
                    param.dataDownsampleFactor = value;
                    firstConnectionFlags.downsample = false;
                    emit UpdatedParametersGUI(-1, cmdType, value);
                    break;
                }

                // Проверка pendingFlags
                if (pendingFlags.downsample)
                {
                    if (param.dataDownsampleFactor == value)
                        pendingFlags.downsample = false;
                }
            }
            break;

        case CommandType::Address:
        case CommandType::Rshunt:
        case CommandType::CurrentLSB:
        case CommandType::OutDivider:
        case CommandType::AvgWnd:
            if (parts.size() == INA226_COUNT + 1)
            {
                bool ok = false;
                QVariant value[INA226_COUNT];

                for (int i = 0; i < INA226_COUNT; ++i)
                {
                    switch (cmdType)
                    {
                    case CommandType::Address: value[i] = parts[i + 1].toUInt(&ok); break;
                    case CommandType::Rshunt:
                    case CommandType::CurrentLSB: value[i] = parts[i + 1].toDouble(&ok); break;
                    case CommandType::OutDivider:
                    case CommandType::AvgWnd: value[i] = parts[i + 1].toUInt(&ok); break;
                    default: continue;
                    }
                }

                if (!ok) continue;

                // Первый раз — обновляем param и GUI
                bool first = false;
                switch (cmdType)
                {
                case CommandType::Address: first = firstConnectionFlags.address; break;
                case CommandType::Rshunt: first = firstConnectionFlags.rshunt; break;
                case CommandType::CurrentLSB: first = firstConnectionFlags.currentLSB; break;
                case CommandType::OutDivider: first = firstConnectionFlags.outDivider; break;
                case CommandType::AvgWnd: first = firstConnectionFlags.avgWnd; break;
                default: break;
                }

                if (first)
                {
                    for (int i = 0; i < INA226_COUNT; ++i)
                    {
                        switch (cmdType)
                        {
                        case CommandType::Address:
                            param.INA226_Addr[i] = value[i].toUInt();
                            firstConnectionFlags.address = false;
                            break;
                        case CommandType::Rshunt:
                            param.Rshunt_INA226[i] = value[i].toDouble();
                            firstConnectionFlags.rshunt = false;
                            break;
                        case CommandType::CurrentLSB:
                            param.Current_LSB_INA226[i] = value[i].toDouble();
                            firstConnectionFlags.currentLSB = false;
                            break;
                        case CommandType::OutDivider:
                            param.OutDivider[i] = value[i].toUInt();
                            firstConnectionFlags.outDivider = false;
                            break;
                        case CommandType::AvgWnd:
                            param.avgWindowSize[i] = value[i].toUInt();
                            firstConnectionFlags.avgWnd = false;
                            break;
                        default: break;
                        }
                        emit UpdatedParametersGUI(i, cmdType, value[i]);
                        continue;
                    }
                }
            }
            break;

        case CommandType::CurrentData:
            if (parts.size() == 5)
            {
                bool ok = true;
                QVector<double> data_log(4);
                float timestamp = parts[0].toFloat(&ok);
                if (!ok) break;

                emit UpdatedTimerValueGUI(timestamp);

                for (int i = 0; i < 4; ++i)
                {
                    double val = parts[i + 1].toDouble(&ok);
                    if (!ok) break;
                    data_log[i] = val;
                    emit UpdatedCurrentValueGUI(i, val);
                }

                emit dataForLogging(timestamp, data_log);
            }
            break;
        }
    }
}
//------------------------------------------------------------------------------
void CurrentMonitor::updateParameterFromGui(int channel, CommandType type, QVariant value)
{
    // Проверка диапазона канала для массивных параметров
    auto validChannel = [this](int ch) { return ch >= 0 && ch < param.INA226_Addr.size(); };

    lastParameterUpdate.restart();  // сохраняем текущее время

    switch (type)
    {
    case CommandType::Address:
        if (validChannel(channel))
        {
            param.INA226_Addr[channel] = value.toUInt();
            pendingFlags.address = true;
        }
        break;

    case CommandType::Rshunt:
        if (validChannel(channel))
        {
            param.Rshunt_INA226[channel] = value.toDouble();
            pendingFlags.rshunt = true;
        }
        break;

    case CommandType::CurrentLSB:
        if (validChannel(channel))
        {
            param.Current_LSB_INA226[channel] = value.toDouble();
            pendingFlags.currentLSB = true;
        }
        break;

    case CommandType::OutDivider:
        if (validChannel(channel))
        {
            param.OutDivider[channel] = value.toUInt();
            pendingFlags.outDivider = true;
        }
        break;

    case CommandType::AvgWnd:
        if (validChannel(channel))
        {
            param.avgWindowSize[channel] = value.toUInt();
            pendingFlags.avgWnd = true;
        }
        break;

    case CommandType::Downsample:
        param.dataDownsampleFactor = value.toUInt();
        pendingFlags.downsample = true;
        break;

    default:
        return;
    }
}
//------------------------------------------------------------------------------
void CurrentMonitor::statusConnection(bool isOpen)
{
    if (!isOpen)
    {
        firstConnectionFlags.address = true;
        firstConnectionFlags.rshunt = true;
        firstConnectionFlags.currentLSB = true;
        firstConnectionFlags.outDivider = true;
        firstConnectionFlags.avgWnd = true;
        firstConnectionFlags.downsample = true;

        pendingFlags.address = false;
        pendingFlags.rshunt = false;
        pendingFlags.currentLSB = false;
        pendingFlags.outDivider = false;
        pendingFlags.avgWnd = false;
        pendingFlags.downsample = false;
        
		statusConnectionComPort = false;
    }
	else
	{
		statusConnectionComPort = true;
	}
}