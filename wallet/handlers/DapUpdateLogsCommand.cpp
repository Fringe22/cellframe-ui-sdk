#include "DapUpdateLogsCommand.h"
#include "Factory/CommandRegistration.h"

DapUpdateLogsCommand::DapUpdateLogsCommand(const QString &asServiceName, QObject *parent, const QString &asLogFile)
    : DapAbstractCommand(asServiceName, parent), m_csLogFile(asLogFile)
{
    qInfo() << "Initialization of DapUpdateLogsCommand...";
}

QVariant DapUpdateLogsCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QStringList params = args.toStringList();
    
    // Guard against empty params to prevent index out of range crash
    if(params.isEmpty())
    {
        qWarning() << "[DapUpdateLogsCommand] respondToClient called with empty params";
        return QJsonDocument(QJsonObject{{RESULT_KEY, QJsonArray()}}).toJson();
    }
    
    m_bufferSize = params[0].toInt();
    readLogFile();

    QJsonArray resultArr;
    for(auto item: m_bufLog)
    {
        resultArr.append(item);
    }
    QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, resultArr}});
    return resultDoc.toJson();
}

///The slot reads logs to the buffer.
void DapUpdateLogsCommand::readLogFile()
{
    QFile dapLogFile(m_csLogFile);
    if (!dapLogFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qWarning() << "The node log file does not open";
        return;
    }
    QTextStream readFile(&dapLogFile);
    m_bufLog.clear();
    while(!readFile.atEnd())
    {
        m_bufLog.append(readFile.readLine());

        if(m_bufLog.size() > m_bufferSize)
        {
             m_bufLog.removeFirst();
        }
    }

    if(readFile.status()!= QTextStream::Ok)
    {
        qWarning() << "Error reading log file";
    }
    dapLogFile.close();
}

REGISTER_COMMAND_READ(DapUpdateLogsCommand, "general")
