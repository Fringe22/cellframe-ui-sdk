#include "DapListWalletsResponse.h"
// #include "CommandType.h"
#include "DapWalletInterface.h"

DapListWalletsResponse::DapListWalletsResponse(QObject *parent)
    : DapListWalletsRequest(parent)
{}

DapListWalletsResponse::DapListWalletsResponse(const OperationContext& context, QObject *parent)
    : DapListWalletsRequest(context, parent)
{}

///Depricated
QMap<QString,QString> DapListWalletsResponse::getListWallets_depricated(const QVariantMap &a_params)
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

        // Support both "Wallet" (wallet list) and "wallet" (some node versions)
        QString tmpName;
        if(walletObject.contains("Wallet"))
        {
            tmpName = walletObject["Wallet"].toString();
        }
        else if(walletObject.contains("wallet"))
        {
            tmpName = walletObject["wallet"].toString();
        }
        else
        {
            continue;
        }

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

QJsonArray DapListWalletsResponse::getListWallets(const QVariantMap &a_params)
{
    QJsonArray walletsArray;

    // Request
    auto respondVar = DapListWalletsRequest::requestToNode(a_params);

    // Parsing
    auto respond = getJsonResult(respondVar,"wallet list");

    QString errorMsg = getError(respond.error);
    if(!errorMsg.isEmpty())
    {
        qWarning() << "Get wallet list. Error:" << errorMsg;
        return walletsArray;
    }

    auto wallets = respond.result[0].toArray();
    for(const auto& item: std::as_const(wallets))
    {
        auto walletObject = item.toObject();

        // Support both "Wallet" (wallet list) and "wallet" (some node versions)
        QString tmpName;
        if(walletObject.contains("Wallet"))
        {
            tmpName = walletObject["Wallet"].toString();
        }
        else if(walletObject.contains("wallet"))
        {
            tmpName = walletObject["wallet"].toString();
        }
        else
        {
            continue;
        }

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
        QJsonObject walletObj;
        walletObj.insert(Dap::JsonKeys::NAME, walletName);
        walletObj.insert(Dap::JsonKeys::STATUS, status);

        QString signs = walletObject.value("signs").toString();
        if(!signs.isEmpty())
        {
            walletObj.insert(Dap::JsonKeys::SIGNS, signs);
            bool deprecated = DapWalletInterface::isSignDeprecated(signs.toStdString());
            walletObj.insert(Dap::JsonKeys::SIGN_DEPRICATED, deprecated);
        }

        walletsArray.append(walletObj);
    }
    return std::move(walletsArray);
}
