#include "DapSrvStakeRemove.h"
#include "handlers/Factory/DapWarkerFactory.h"

DapSrvStakeRemove::DapSrvStakeRemove(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapSrvStakeRemove::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject resultObj;

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapSrvStakeRemove> reg("DapSrvStakeRemove");
