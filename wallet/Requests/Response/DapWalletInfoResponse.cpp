#include "DapWalletInfoResponse.h"
// #include "CommandType.h"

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
