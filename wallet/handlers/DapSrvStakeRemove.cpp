#include "DapSrvStakeRemove.h"
#include "handlers/Factory/DapWorkerFactory.h"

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
