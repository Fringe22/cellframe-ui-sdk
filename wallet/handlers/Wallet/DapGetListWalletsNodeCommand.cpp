#include "DapGetListWalletsNodeCommand.h"
#include "Response/DapListWalletsResponse.h"

DapGetListWalletsNodeCommand::DapGetListWalletsNodeCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetListWalletsNodeCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();
    QJsonObject resultObject;
    QJsonArray walletsArray = DapListWalletsResponse().getListWallets(paramsMap);

    QJsonDocument walletsDoc;

    resultObject.insert(Dap::JsonKeys::RESULT_KEY, walletsArray);
    addWeb3Result(resultObject, args);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}
