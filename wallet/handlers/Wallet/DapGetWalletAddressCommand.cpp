#include "DapGetWalletAddressCommand.h"
#include "DapWalletInterface.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"
#include <DapJsonCpp/DapJsonDocument.h>

DapGetWalletAddressCommand::DapGetWalletAddressCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetWalletAddressCommand::executeCommand(const DapJsonObject& params)
{
    std::vector<std::string> networkList;
    if(params.contains(Dap::KeysParam::NETWORK_LIST))
    {
        DapJsonArray netArr = params.value(Dap::KeysParam::NETWORK_LIST).toArray();
        for(int i = 0; i < netArr.size(); ++i)
        {
            networkList.push_back(netArr.at(i).toString());
        }
    }

    std::string path = params.value(Dap::KeysParam::WALLET_PATH).toString();
    std::string walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();

    unsigned int res = 0;

    DapJsonArray resultArr;
    for(const auto& net : networkList)
    {
        std::string address = DapWalletInterface::getWalletAddress(walletName, path, net, res);
        if(address.empty())
        {
            break;
        }
        DapJsonObject netAddr;
        netAddr.insert(Dap::KeysParam::NETWORK_NAME, DapJsonValue(net));
        netAddr.insert(Dap::KeysParam::WALLET_ADDRESS, DapJsonValue(address));
        resultArr.append(DapJsonValue(netAddr));
    }

    DapJsonObject resultObject;
    resultObject.insert(Dap::KeysParam::WALLET_NAME, DapJsonValue(walletName));
    resultObject.insert(Dap::KeysParam::RESULT_ARRAY, DapJsonValue(resultArr));

    DapJsonObject mainObject;
    mainObject.insert(RESULT_KEY, DapJsonValue(resultObject));
    if(resultArr.isEmpty() && res == 2)
    {
        DapJsonObject errObj;
        errObj.insert(Dap::JsonKeys::MESSAGE, DapJsonValue(std::string("Wallet not found")));
        errObj.insert(Dap::JsonKeys::STATUS, DapJsonValue(static_cast<int>(res)));
        mainObject.insert(ERROR_KEY, DapJsonValue(errObj));
    }
    return DapJsonValue(mainObject);
}

REGISTER_COMMAND_READ(DapGetWalletAddressCommand, "wallet")
