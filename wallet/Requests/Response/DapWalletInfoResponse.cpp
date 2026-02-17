#include "DapWalletInfoResponse.h"
#include "Helpers/CommandKeys.h"
#include <QDateTime>

DapWalletInfoResponse::DapWalletInfoResponse(QObject *parent)
    : DapWalletInfoRequest(parent)
{}

DapWalletInfoResponse::DapWalletInfoResponse(const OperationContext& context, QObject *parent)
    : DapWalletInfoRequest(context, parent)
{}

DapWalletSpace::WalletInfoType DapWalletInfoResponse::getWalletInfo(const QVariantMap &a_params)
{
    DapWalletSpace::WalletInfoType result;
    DapWalletSpace::BalanceType token;

    auto respondInfo = DapWalletInfoRequest::requestToNode(a_params);

    if(respondInfo.isNull())
    {
        return result;
    }
    auto resultJson = getJsonResult(respondInfo, "wallet info");

    if(resultJson.result.isNull() || !resultJson.result.isArray()
        || !resultJson.result.toArray().first().isArray() || !resultJson.result.toArray().first().toArray().first().isObject())
    {
        qWarning() << "[DapWalletInfoResponse] the node output has been changed.";
        return result;
    }
    auto resultObject = resultJson.result.toArray().first().toArray().first().toObject();

    result.walletName = resultObject.value("wallet").toString();
    result.address = resultObject.value("addr").toString();
    result.networkName = resultObject.value("network").toString();
    result.walletSignType = resultObject.value("signs").toString();

    auto tokensArray = resultObject["tokens"].toArray();
    for(auto item: std::as_const(tokensArray))
    {
        QJsonObject obj = item.toObject();
        token.coins = obj.value("coins").toString();
        token.datoshi = obj.value("datoshi").toString();
        auto tokenObj = obj.value("token").toObject();
        if(tokenObj.contains("ticker"))
        {
            token.token = tokenObj.value("ticker").toString();
        }
        else
        {
            qWarning() << "The ticker was not found";
        }
        if(tokenObj.contains("description"))
        {
            token.description = tokenObj.value("description").toString();
        }
        else
        {
            qWarning() << "The description was not found";
        }

        if(!token.token.isEmpty() && !token.coins.isEmpty() && !token.datoshi.isEmpty())
        {
            result.tokenList.append(token);
            token.token.clear();
            token.coins.clear();
            token.datoshi.clear();
        }
        else
        {
            qWarning() << "There are problems when parsing tokens";
        }
    }
    return result;
}

WalletNetworkFetchResult DapWalletInfoResponse::getNetworkObject(const QVariantMap& params)
{
    WalletNetworkFetchResult fetchResult;

    auto walletInfoType = getWalletInfo(params);
    if(walletInfoType.address.isEmpty() && walletInfoType.tokenList.isEmpty())
    {
        return fetchResult;
    }

    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();

    // Build CommonWallet::WalletNetworkInfo for manager cache
    CommonWallet::WalletNetworkInfo& netInfo = fetchResult.networkInfo;
    netInfo.network = network;
    netInfo.address = walletInfoType.address;
    netInfo.isLoad = true;
    netInfo.lastUpdated = QDateTime::currentMSecsSinceEpoch();

    // Build JSON tokens array and WalletTokensInfo list simultaneously
    QJsonArray tokenArray;
    for(const auto& token : walletInfoType.tokenList)
    {
        // For WalletNetworkInfo
        CommonWallet::WalletTokensInfo tokenInfo;
        tokenInfo.tokenName = token.token;
        tokenInfo.value = token.coins;
        tokenInfo.datoshi = token.datoshi;
        tokenInfo.ticker = token.token;
        tokenInfo.network = network;
        tokenInfo.isLoad = true;
        netInfo.networkInfo.append(std::move(tokenInfo));

        // For JSON response
        QJsonObject tokenObj;
        tokenObj.insert(Dap::JsonKeys::TOKEN_NAME, token.token);
        tokenObj.insert(Dap::JsonKeys::BALANCE, token.coins);
        tokenObj.insert(Dap::JsonKeys::DATOSHI, token.datoshi);
        tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, QString());
        tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, QString());
        tokenArray.append(tokenObj);
    }

    // Build network JSON object
    QJsonObject networkObj;
    networkObj.insert(Dap::JsonKeys::TOKENS, tokenArray);
    networkObj.insert(Dap::JsonKeys::ADDRESS, walletInfoType.address);
    networkObj.insert(Dap::JsonKeys::NETWORK, network);
    networkObj.insert(Dap::JsonKeys::SIGN_TYPE, walletInfoType.walletSignType);

    fetchResult.networkJsonObject = networkObj;
    fetchResult.walletSignType = walletInfoType.walletSignType;
    fetchResult.success = true;

    return fetchResult;
}
