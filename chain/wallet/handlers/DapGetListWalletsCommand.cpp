#include "DapGetListWalletsCommand.h"
#include "SDKInterface/DapWalletInterface.h"

DapGetListWalletsCommand::DapGetListWalletsCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetListWalletsCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QString nodeMode = DapCommandList::getNodeMode(args.toStringList());

    QJsonDocument walletsDoc;
    QJsonArray walletsArray;
    if(Dap::NodeMode::LOCAL_MODE == nodeMode)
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
        walletsArray = DapWalletInterface::getWalletList();
    }

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, walletsArray);
    addWeb3Result(resultObject, args);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}
