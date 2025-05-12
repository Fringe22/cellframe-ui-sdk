#include "DapGetHistoryExecutedCmdCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"

DapGetHistoryExecutedCmdCommand::DapGetHistoryExecutedCmdCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
    QDir().mkpath(QFileInfo(cmdHistory).path());
    m_File = new QFile(cmdHistory, this);
}

QVariant DapGetHistoryExecutedCmdCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonArray historyExecutedCmd;

    if(!m_File->open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, historyExecutedCmd}}));
        return resultDoc.toJson();
    }

    while (!m_File->atEnd())
    {
        historyExecutedCmd.append(QJsonValue(QString::fromLatin1(m_File->readLine()).trimmed()));
    }
    m_File->close();

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, historyExecutedCmd}}));
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapGetHistoryExecutedCmdCommand> reg("DapGetHistoryExecutedCmdCommand");
