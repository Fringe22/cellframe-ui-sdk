#include "DapListTokensResponse.h"
// #include "CommandType.h"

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
            QString key = "sig_pkeys";
            if(tokenObj.contains("signatures_public_keys") )
            {
                key = "signatures_public_keys";
            }
            for(auto sign : tokenObj.value(key).toArray())
            {
                QJsonObject signObj = sign.toObject();
                LedgerSpace::StatusToken status;
                {
                    QString size = "pkey_size";
                    if(tokenObj.contains("bytes") )
                    {
                        size = "bytes";
                    }
                    status.bytes    = QString::number(signObj.value(size).toInt());
                }
                {
                    QString hash = "pkey_hash";
                    if(tokenObj.contains("hash") )
                    {
                        hash = "hash";
                    }
                    status.hash    = signObj.value(hash).toString();
                }

                status.signType = signObj.value("pkey_type").toString();

                tokenData.statusList.append(std::move(status));
            }

            tokenData.tokenName       = tokenObj.value("token_name").toString();
            {
                QString key = "type";
                if(tokenObj.contains("subtype") )
                {
                    key = "subtype";
                }
                tokenData.type            = tokenObj.value(key).toString();
            }

            // Handle both string and array formats for flags
            // Backend returns "NONE" as string, but other flags as JSON array like ["ALL_ALLOWED"]
            QJsonValue flagsValue = tokenObj.value("flags");
            if (flagsValue.isArray()) {
                QStringList flagsList;
                for (const auto &flag : flagsValue.toArray()) {
                    flagsList.append(flag.toString());
                }
                tokenData.flags = flagsList.join(", ");
            } else {
                tokenData.flags = flagsValue.toString();
            }
            tokenData.supplyCurrent   = tokenObj.value("supply_current").toString();
            tokenData.supplyTotal     = tokenObj.value("supply_total").toString();
            tokenData.decimals        = tokenObj.value("decimals").toString();
            tokenData.tickerTokenFrom = tokenObj.value("ticker_token_from").toString(); // does's contains in reply
            tokenData.emissionRate    = tokenObj.value("emission_rate").toString();     // does's contains in reply
            tokenData.totalEmission   = QString::number(tokenObj.value("total_emissions").toInt());
            {
                QString key = "auth_sig_valid";
                if(tokenObj.contains("auth_signs_valid") )
                {
                    key = "auth_signs_valid";
                }
                tokenData.authValid       = QString::number(tokenObj.value(key).toInt());
            }
            {
                QString key = "auth_sig_total";
                if(tokenObj.contains("auth_signs_total") )
                {
                    key = "auth_signs_total";
                }
                tokenData.authTotal       = QString::number(tokenObj.value(key).toInt());
            }

            tokenData.descriprion     = tokenObj.value("description").toString();

            result.insert(tokenData.tokenName, tokenData);
        }
    }

    return result;
}
