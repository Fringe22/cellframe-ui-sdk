#include "DapGetWalletInfoCommand.h"
#include "DapCoin.h"
#include "DapWalletInterface.h"
#include "Response/DapListNetworksResponse.h"
#include "Response/DapWalletInfoResponse.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include "Helpers/CommandKeys.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetWalletInfoCommand"

DapGetWalletInfoCommand::DapGetWalletInfoCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetWalletInfoCommand::executeCommand(const DapJsonObject& params)
{
    if(isShuttingDown())
    {
        dapWarning() << "[" << name() << "] Aborting executeCommand - application is shutting down";
        DapJsonObject errorObj;
        errorObj.insert(ERROR_KEY, DapJsonValue(std::string("Wallet info request aborted - application shutting down")));
        return DapJsonValue(errorObj);
    }

    std::string network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    std::string walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();

    std::string nodeUrlStr = operationContext().nodeUrl;
    if(nodeUrlStr.empty())
    {
        nodeUrlStr = params.value(Dap::KeysParam::NODE_URL).toString();
    }

    auto getNetworkObject = [this, &nodeUrlStr](const std::string& walletName, const std::string& walletAddress, const std::string& networkName) -> DapJsonObject
    {
        Dap::ParamMap request = {
            {Dap::KeysParam::WALLET_NAME, walletName},
            {Dap::KeysParam::WALLET_ADDRESS, walletAddress},
            {Dap::KeysParam::NETWORK_NAME, networkName},
            {Dap::KeysParam::NODE_URL, nodeUrlStr}
        };
        auto result = DapWalletInfoResponse().getWalletInfo(request);
        std::string addr = walletAddress.empty() ? result.address : walletAddress;

        DapJsonArray tokenArray;
        for(const auto& token : result.tokenList)
        {
            DapJsonObject tokenObj;
            tokenObj.insert(Dap::JsonKeys::TOKEN_NAME, DapJsonValue(token.token));
            tokenObj.insert(Dap::JsonKeys::BALANCE, DapJsonValue(token.coins));
            tokenObj.insert(Dap::JsonKeys::DATOSHI, DapJsonValue(token.datoshi));
            tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, DapJsonValue(std::string()));
            tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, DapJsonValue(std::string()));

            std::string availableDatoshi, availableCoins;
            if(getAvailableBalance(addr, token.datoshi, token.token, availableDatoshi, availableCoins))
            {
                tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, DapJsonValue(availableCoins));
                tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, DapJsonValue(availableDatoshi));
            }
            tokenArray.append(DapJsonValue(tokenObj));
        }

        DapJsonObject networkObj;
        networkObj.insert(Dap::JsonKeys::TOKENS, DapJsonValue(tokenArray));
        networkObj.insert(Dap::JsonKeys::ADDRESS, DapJsonValue(result.address));
        networkObj.insert(Dap::JsonKeys::NETWORK, DapJsonValue(networkName));
        networkObj.insert(Dap::JsonKeys::SIGN_TYPE, DapJsonValue(result.walletSignType));
        return networkObj;
    };

    DapJsonObject resultObj;
    resultObj.insert(Dap::JsonKeys::WALLET_NAME, DapJsonValue(walletName));
    resultObj.insert(Dap::JsonKeys::WALLET_ADDRESS, DapJsonValue(walletAddr));
    resultObj.insert(Dap::JsonKeys::NETWORK_NAME, DapJsonValue(network));

    if(!network.empty())
    {
        auto networkObj = getNetworkObject(walletName, walletAddr, network);
        resultObj.insert(Dap::JsonKeys::NETWORK, DapJsonValue(networkObj));

        DapJsonArray networksArray;
        networksArray.append(DapJsonValue(networkObj));
        resultObj.insert("networks", DapJsonValue(networksArray));
    }
    else
    {
        DapJsonArray networksArray;
        Dap::ParamMap netParams = {{Dap::KeysParam::NODE_URL, nodeUrlStr}};
        std::vector<std::string> allNetworks;
        {
            auto networks = DapListNetworksResponse().getListNetworks(netParams);
            for(const auto& n : networks)
            {
                allNetworks.push_back(n);
            }
        }

        std::string path = params.value(Dap::KeysParam::WALLET_PATH).toString();
        if(path.empty())
        {
            path = getWalletPath(walletName);
        }

        if(path.empty() || isNodeWallet(walletName))
        {
            for(const auto& net : allNetworks)
            {
                auto netObj = getNetworkObject(walletName, "", net);
                networksArray.append(DapJsonValue(netObj));
            }
        }
        else
        {
            unsigned int res = 0;
            for(const auto& net : allNetworks)
            {
                std::string address = DapWalletInterface::getWalletAddress(walletName, path, net, res);
                if(address.empty())
                {
                    continue;
                }
                auto netObj = getNetworkObject(walletName, address, net);
                networksArray.append(DapJsonValue(netObj));
            }
        }
        resultObj.insert("networks", DapJsonValue(networksArray));
    }

    DapJsonObject outputObj;
    outputObj.insert(RESULT_KEY, DapJsonValue(resultObj));
    return DapJsonValue(outputObj);
}

bool DapGetWalletInfoCommand::getAvailableBalance(const std::string& walletAddr, const std::string& datoshi, const std::string& ticker,
                                                  std::string& availableDatoshi, std::string& availableCoins)
{
    (void)walletAddr;
    (void)datoshi;
    (void)ticker;
    (void)availableDatoshi;
    (void)availableCoins;
    return false;
}

void DapGetWalletInfoCommand::forceStopAllOperations()
{
    DapAbstractCommand::forceStopAllOperations();
}

std::string DapGetWalletInfoCommand::getWalletPath(const std::string& walletName)
{
    (void)walletName;
    return std::string();
}

bool DapGetWalletInfoCommand::isNodeWallet(const std::string& walletName)
{
    (void)walletName;
    return false;
}

REGISTER_COMMAND_READ(DapGetWalletInfoCommand, "wallet")
