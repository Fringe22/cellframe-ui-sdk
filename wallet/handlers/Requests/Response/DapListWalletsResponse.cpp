#include "DapListWalletsResponse.h"
#include "handlers/CommandType.h"

DapListWalletsResponse::DapListWalletsResponse(QObject *parent)
    : DapListWalletsRequest(parent)
{}

QMap<QString,QString> DapListWalletsResponse::getListWallets(const QVariantMap &a_params)
{
    QMap<QString, QString> listWallets;

    // Request
    auto respondVar = DapListWalletsRequest::requestToNode(a_params);

    // Parsing
    auto respond = getJsonResult(respondVar,"wallet list");

    QString errorMsg = getError(respond.error);
    if(!errorMsg.isEmpty())
    {
        qWarning() << "Get wallet list. Error:" << errorMsg;
        return listWallets;
    }

    auto wallets = respond.result[0].toArray();
    for(const auto& item: std::as_const(wallets))
    {
        auto walletObject = item.toObject();

        if(!walletObject.contains("Wallet"))
        {
            continue;
        }
        QString tmpName = walletObject["Wallet"].toString();
        auto tmpList = tmpName.split(".");
        if(tmpList.size() != 2)
        {
            continue;
        }
        if(tmpList[1] != "dwallet")
        {
            continue;
        }
        QString walletName = tmpList.first();
        if(!walletObject.contains("status"))
        {
            qWarning() << "The result is not a list.";
            continue;
        }
        QString status = walletObject.value("status").toString();
        if(status == "protected-inactive")
        {
            status = Dap::WalletStatus::NON_ACTIVE_KEY;
        }
        else if(status == "protected-active")
        {
            status = Dap::WalletStatus::ACTIVE_KEY;
        }
        else if(status == "unprotected")
        {
            status = "";
        }
        else
        {
            continue;
        }
        listWallets.insert(walletName, status);
    }
    return std::move(listWallets);
}
