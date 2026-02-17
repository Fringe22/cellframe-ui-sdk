#include "DapGetHistoryExecutedCmdCommand.h"
#include "Factory/CommandRegistration.h"

DapGetHistoryExecutedCmdCommand::DapGetHistoryExecutedCmdCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetHistoryExecutedCmdCommand::respondToClient(const QVariant &args)
{
    // DapAbstractCommand::respondToClient(args);

    QJsonArray historyExecutedCmd;
    QVariantMap paramsMap = args.toMap();
    QString filePath = paramsMap.value(Dap::KeysParam::PATH).toString();
    if(filePath.isEmpty())
    {
        qWarning() << "[DapGetHistoryExecutedCmdCommand] path not found";
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, historyExecutedCmd}}));
        return resultDoc.toJson();
    }

    QFile file(filePath, this);

    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qWarning() << "[DapGetHistoryExecutedCmdCommand] file is not open";
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, historyExecutedCmd}}));
        return resultDoc.toJson();
    }

    while (!file.atEnd())
    {
        historyExecutedCmd.append(QJsonValue(QString::fromLatin1(file.readLine()).trimmed()));
    }
    file.close();

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, historyExecutedCmd}}));
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetHistoryExecutedCmdCommand, "history")
