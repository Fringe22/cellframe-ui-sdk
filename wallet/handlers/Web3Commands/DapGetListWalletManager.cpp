#include "DapGetListWalletManager.h"
#include "WalletsManager/DapWalletsManager.h"

DapGetListWalletManager::DapGetListWalletManager(const std::string& name)
    : DapBaseManagerCommand(name)
{
}

DapJsonValue DapGetListWalletManager::executeCommand(const DapJsonObject& params)
{
    DapBaseManagerCommand::executeCommand(params);
    auto walletsInfo = getManagerProvider()->getWalletManager()->getWalletsInfo();
    DapJsonArray walletsArray;
    for(const auto& wallet : walletsInfo)
    {
        DapJsonObject walletObject;
        walletObject.insert("name", DapJsonValue(wallet.walletName.toStdString()));
        walletObject.insert("status", DapJsonValue(wallet.status.toStdString()));
        walletsArray.append(DapJsonValue(walletObject));
    }

    DapJsonObject resultObject;
    resultObject.insert(Dap::JsonKeys::RESULT_KEY, DapJsonValue(walletsArray));

    return DapJsonValue(resultObject);
}
