#include "DapGetListWalletsNodeCommand.h"
#include "SDKInterface/DapWalletInterface.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/Response/DapListWalletsResponse.h"

DapGetListWalletsNodeCommand::DapGetListWalletsNodeCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetListWalletsNodeCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonArray walletsArray;
    QVariantMap paramsMap = args.toMap();
    QJsonObject resultObject;
    auto listWallet = DapListWalletsResponse().getListWallets(paramsMap);

    for(const auto &key: listWallet.keys())
    {
        QJsonObject walletObj;
        walletObj.insert(Dap::JsonKeys::NAME, key);
        walletObj.insert(Dap::JsonKeys::STATUS, listWallet.value(key));
        walletsArray.append(walletObj);
    }

    QJsonDocument walletsDoc;

    resultObject.insert(Dap::JsonKeys::RESULT_KEY, walletsArray);
    addWeb3Result(resultObject, args);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}

static DapWorkerAutoRegistrar<DapGetListWalletsNodeCommand> reg("DapGetListWalletsNodeCommand");
