#include "DapSaveHistoryExecutedCmdCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include <QDateTime>

DapSaveHistoryExecutedCmdCommand::DapSaveHistoryExecutedCmdCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
    QDir().mkpath(QFileInfo(cmdHistory).path());
    m_file = new QFile(cmdHistory, this);
}

QVariant DapSaveHistoryExecutedCmdCommand::respondToClient(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();
    QString command = paramsMap.value(Dap::KeysParam::COMMAND_KEY).toString();

    if (!m_file->open(QIODevice::Append | QIODevice::ReadWrite))
        return QVariant();

    QDateTime currentDateTime = QDateTime::currentDateTime();
    QString formattedDateTime = currentDateTime.toString("dd.MM.yy - hh:mm:ss");

    m_file->write('[' + formattedDateTime.toUtf8() + "] " + command.toUtf8() + '\n');
    m_file->close();
    return QVariant();
}

static DapWorkerAutoRegistrar<DapSaveHistoryExecutedCmdCommand> reg("DapSaveHistoryExecutedCmdCommand");
