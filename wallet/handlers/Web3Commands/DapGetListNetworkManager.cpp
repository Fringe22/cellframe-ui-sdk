#include "DapGetListNetworkManager.h"
#include "Factory/CommandRegistration.h"

DapGetListNetworkManager::DapGetListNetworkManager(const std::string& name)
    : DapBaseManagerCommand(name)
{
}

DapJsonValue DapGetListNetworkManager::executeCommand(const DapJsonObject& /*params*/)
{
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

REGISTER_COMMAND_READ(DapGetListNetworkManager, "web3")
