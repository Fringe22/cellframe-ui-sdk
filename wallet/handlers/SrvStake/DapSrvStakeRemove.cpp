#include "DapSrvStakeRemove.h"
#include "Factory/CommandRegistration.h"

DapSrvStakeRemove::DapSrvStakeRemove(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapSrvStakeRemove::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject resultObj;

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapSrvStakeRemove, "staking")
