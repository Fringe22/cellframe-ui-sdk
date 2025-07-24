#include "DapListTokensResponse.h"
#include "CommandType.h"

DapListTokensResponse::DapListTokensResponse(QObject *parent)
    : DapListTokensRequest(parent)
{}

QMap<QString, LedgerSpace::TokensData> DapListTokensResponse::getListTokens(const QVariantMap &a_params)
{
    auto respondCommand = DapListTokensRequest::requestToNode(a_params);
    auto respondConvert = getJsonResult(respondCommand, "ledger list coins");

    QMap<QString, LedgerSpace::TokensData> result;

    if(!respondConvert.error.toString().isEmpty())
    {
        qWarning()<<respondConvert.error.toString();
    }
    else
    {
        for(auto token : respondConvert.result.toArray().first().toArray())
        {
            QJsonObject tokenObj = token.toObject();
            LedgerSpace::TokensData tokenData;

            for(auto sign : tokenObj.value("sig_pkeys").toArray())
            {
                QJsonObject signObj = sign.toObject();
                LedgerSpace::StatusToken status;
                status.bytes    = QString::number(signObj["pkey_size"].toInt());
                status.hash     = signObj.value("pkey_hash").toString();
                status.signType = signObj.value("pkey_type").toString();

                tokenData.statusList.append(std::move(status));
            }

            tokenData.tokenName       = tokenObj.value("token_name").toString();
            tokenData.type            = tokenObj.value("subtype").toString();
            tokenData.flags           = tokenObj.value("flags").toString();
            tokenData.supplyCurrent   = tokenObj.value("supply_current").toString();
            tokenData.supplyTotal     = tokenObj.value("supply_total").toString();
            tokenData.decimals        = tokenObj.value("decimals").toString();
            tokenData.tickerTokenFrom = tokenObj.value("ticker_token_from").toString(); // does's contains in reply
            tokenData.emissionRate    = tokenObj.value("emission_rate").toString();     // does's contains in reply
            tokenData.totalEmission   = QString::number(tokenObj.value("total_emissions").toInt());
            tokenData.authValid       = QString::number(tokenObj.value("auth_sig_valid").toInt());
            tokenData.authTotal       = QString::number(tokenObj.value("auth_sig_total").toInt());
            tokenData.descriprion     = tokenObj.value("description").toString();

            result.insert(tokenData.tokenName, tokenData);
        }
    }

    return result;
}
