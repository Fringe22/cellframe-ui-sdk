#include "DapSaveHistoryExecutedCmdCommand.h"
#include "Factory/CommandRegistration.h"
#include <QDateTime>

DapSaveHistoryExecutedCmdCommand::DapSaveHistoryExecutedCmdCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapSaveHistoryExecutedCmdCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();
    QString command = paramsMap.value(Dap::KeysParam::COMMAND_KEY).toString();

    QString filePath = paramsMap.value(Dap::KeysParam::PATH).toString();
    if(filePath.isEmpty())
    {
        qWarning() << "[DapGetHistoryExecutedCmdCommand] path not found";
        return QVariant();
    }

    QFile file(filePath, this);
    if (!file.open(QIODevice::Append | QIODevice::ReadWrite))
        return QVariant();

    QDateTime currentDateTime = QDateTime::currentDateTime();
    QString formattedDateTime = currentDateTime.toString("dd.MM.yy - hh:mm:ss");

    file.write('[' + formattedDateTime.toUtf8() + "] " + command.toUtf8() + '\n');
    file.close();
    return QVariant();
}

REGISTER_COMMAND_READ(DapSaveHistoryExecutedCmdCommand, "history")
