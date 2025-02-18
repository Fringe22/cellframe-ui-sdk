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
    QVariantMap params = args.toMap();

    QString nodeMode = DapCommandList::getNodeMode(args);

    if(nodeMode != Dap::NodeMode::LOCAL_MODE)
    {
        QStringList pathList = params.value(Dap::KeysParam::PATH_LIST).toStringList();
        QString pathWallet = params.value(Dap::KeysParam::PATH_WALLET).toString();
        if(!pathWallet.isEmpty())
        {
            pathList.append(pathWallet);
        }
        walletsArray = DapWalletInterface::getWalletList(pathList);
    }
    else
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

    QJsonDocument walletsDoc;
    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, walletsArray);
    addWeb3Result(resultObject, args);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}
