#include "DapGetListWalletsCommand.h"
#include "SDKInterface/DapWalletInterface.h"

DapGetListWalletsCommand::DapGetListWalletsCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetListWalletsCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonArray walletsArray;

    //TODO: We will not transfer the temporary version to the web3 map yet.
    if(args.type() == QVariant::StringList)
    {
        auto resources = cmdList->getListWallets();

        for(const auto &key: resources.keys())
        {
            QJsonObject walletObj;
            walletObj.insert("name", key);
            walletObj.insert("status", resources[key]);
            walletsArray.append(walletObj);
        }
    }
    else
    {
        QVariantMap params = args.toMap();
        QStringList pathList = params[Dap::KeysParam::PATH_LIST].toStringList();
        walletsArray = DapWalletInterface::getWalletList(pathList);
    }
    QJsonDocument walletsDoc;
    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, walletsArray);
    addWeb3Result(resultObject, args);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}
