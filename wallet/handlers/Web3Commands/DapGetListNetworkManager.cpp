#include "DapGetListNetworkManager.h"
#include "handlers/Factory/DapWarkerFactory.h"

DapGetListNetworkManager::DapGetListNetworkManager(const QString &asServicename, QObject *parent, DataManagerCallback handler)
    : DapBaseManagerCommand(asServicename, parent, handler)
{
}

QVariant DapGetListNetworkManager::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto netList = getDataManager()->getNetworkList();
    QJsonArray networksArray;
    for(const auto& network: netList)
    {
        networksArray.append(network);
    }

    QJsonObject resultObject;
    QJsonDocument walletsDoc;

    resultObject.insert(Dap::JsonKeys::RESULT_KEY, networksArray);
    addWeb3Result(resultObject, args);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}

static DapWorkerAutoRegistrar<DapGetListNetworkManager> reg("DapGetListNetworkManager");
