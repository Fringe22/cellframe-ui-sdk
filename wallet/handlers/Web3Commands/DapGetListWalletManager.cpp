#include "DapGetListWalletManager.h"
#include "DataManager/WalletsManager/DapWalletsManager.h"
#include "handlers/Factory/DapWarkerFactory.h"
DapGetListWalletManager::DapGetListWalletManager(const QString &asServicename, QObject *parent, DataManagerCallback handler)
    : DapBaseManagerCommand(asServicename, parent, handler)
{
}

QVariant DapGetListWalletManager::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto walletsInfo = getDataManager()->getWalletManager()->getWalletsInfo();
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
    addWeb3Result(resultObject, args);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}

static DapWorkerAutoRegistrar<DapGetListWalletManager> reg("DapGetListWalletManager");
