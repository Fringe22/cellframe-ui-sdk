#include "DapGetListWalletsNodeCommand.h"
#include "Response/DapListWalletsResponse.h"
#include "Factory/CommandRegistration.h"
#include "DapRequestBoundary.h"

DapGetListWalletsNodeCommand::DapGetListWalletsNodeCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetListWalletsNodeCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();
    QJsonObject resultObject;
    auto walletEntries = DapListWalletsResponse().getListWallets(Dap::toParamMap(paramsMap));

    QJsonArray walletsArray;
    for(const auto& entry : walletEntries)
    {
        QJsonObject walletObj;
        walletObj.insert("name", QString::fromStdString(entry.name));
        walletObj.insert("status", QString::fromStdString(entry.status));
        walletObj.insert("signs", QString::fromStdString(entry.signs));
        walletObj.insert("signDeprecated", entry.signDeprecated);
        walletsArray.append(walletObj);
    }

    QJsonDocument walletsDoc;

    resultObject.insert(Dap::JsonKeys::RESULT_KEY, walletsArray);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetListWalletsNodeCommand, "wallet")
