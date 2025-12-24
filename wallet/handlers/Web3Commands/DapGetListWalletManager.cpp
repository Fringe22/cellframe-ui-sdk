#include "DapGetListWalletManager.h"
#include "WalletsManager/DapWalletsManager.h"
#include "Factory/CommandRegistration.h"

DapGetListWalletManager::DapGetListWalletManager(const QString &asServicename, QObject *dataManager)
    : DapBaseManagerCommand(asServicename, dataManager)
{
}

QVariant DapGetListWalletManager::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto walletsInfo = getManagerProvider()->getWalletManager()->getWalletsInfo();
    QJsonArray walletsArray;
    for(const auto& wallet: walletsInfo)
    {
        QJsonObject walletObject;
        walletObject.insert("name", wallet.walletName);
        walletObject.insert("status", wallet.status);
        if(!wallet.path.isEmpty())
        {
            walletObject.insert("path", wallet.path);
        }
        walletsArray.append(std::move(walletObject));
    }

    QJsonObject resultObject;
    QJsonDocument walletsDoc;

    resultObject.insert(Dap::JsonKeys::RESULT_KEY, walletsArray);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetListWalletManager, "wallet")
