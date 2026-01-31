#include "DapGetListWalletsNodeCommand.h"
#include "Response/DapListWalletsResponse.h"
#include "Factory/CommandRegistration.h"

DapGetListWalletsNodeCommand::DapGetListWalletsNodeCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetListWalletsNodeCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();
    QJsonObject resultObject;
    QJsonArray walletsArray = DapListWalletsResponse(operationContext()).getListWallets(paramsMap);

    QJsonDocument walletsDoc;

    resultObject.insert(Dap::JsonKeys::RESULT_KEY, walletsArray);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetListWalletsNodeCommand, "wallet")
