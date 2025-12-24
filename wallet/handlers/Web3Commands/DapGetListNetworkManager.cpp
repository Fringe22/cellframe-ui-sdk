#include "DapGetListNetworkManager.h"
#include "Factory/CommandRegistration.h"

DapGetListNetworkManager::DapGetListNetworkManager(const QString &asServicename, QObject *dataManager)
    : DapBaseManagerCommand(asServicename, dataManager)
{
}

QVariant DapGetListNetworkManager::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto netList = getManagerProvider()->getNetworkList();
    QJsonArray networksArray;
    for(const auto& network: netList)
    {
        networksArray.append(network);
    }

    QJsonObject resultObject;
    QJsonDocument walletsDoc;

    resultObject.insert(Dap::JsonKeys::RESULT_KEY, networksArray);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetListNetworkManager, "web3")
