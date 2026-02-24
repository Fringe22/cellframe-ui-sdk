#include "DapGetListNetworkManager.h"

DapGetListNetworkManager::DapGetListNetworkManager(const std::string& name)
    : DapBaseManagerCommand(name)
{
}

DapJsonValue DapGetListNetworkManager::executeCommand(const DapJsonObject& params)
{
    DapBaseManagerCommand::executeCommand(params);
    auto netList = getManagerProvider()->getNetworkList();
    DapJsonArray networksArray;
    for(const auto& network : netList)
    {
        networksArray.append(DapJsonValue(network.toStdString()));
    }

    DapJsonObject resultObject;
    resultObject.insert(Dap::JsonKeys::RESULT_KEY, DapJsonValue(networksArray));

    return DapJsonValue(resultObject);
}
