#include "DapGetListWalletsAppCommand.h"
#include "SDKInterface/DapWalletInterface.h"
#include "handlers/Factory/DapWarkerFactory.h"

DapGetListWalletsAppCommand::DapGetListWalletsAppCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetListWalletsAppCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonArray walletsArray;
    QVariantMap paramsMap = args.toMap();
    QJsonObject resultObject;
    QStringList pathList;
    if(paramsMap.contains(Dap::KeysParam::PATH_LIST))
    {
        pathList = paramsMap.value(Dap::KeysParam::PATH_LIST).toStringList();
    }
    else if(paramsMap.contains(Dap::KeysParam::PATH_WALLET))
    {
        pathList.append(paramsMap.value(Dap::KeysParam::PATH_WALLET).toString());
    }
    else
    {
        QJsonObject errorObject({{"message", "there are no ways to find wallets."}});
        resultObject.insert(Dap::JsonKeys::ERROR_KEY, errorObject);
    }

    walletsArray = DapWalletInterface::getWalletList(pathList);

    QJsonDocument walletsDoc;

    resultObject.insert(Dap::JsonKeys::RESULT_KEY, walletsArray);
    addWeb3Result(resultObject, args);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}

static DapWorkerAutoRegistrar<DapGetListWalletsAppCommand> reg("DapGetListWalletsAppCommand");
