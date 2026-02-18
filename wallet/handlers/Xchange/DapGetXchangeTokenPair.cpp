#include "DapGetXchangeTokenPair.h"
#include "../DapTypes/DapCoin.h"
#include "DapRequestBoundary.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Xchange/DapXchangeTokenPairListRequest.h"
#include "Response/DapListNetworksResponse.h"

DapGetXchangeTokenPair::DapGetXchangeTokenPair(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetXchangeTokenPair::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    // Get nodeUrl from operation context
    QString currentNodeUrl = nodeUrl();
    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QStringList netList;
    if(!net.isEmpty())
    {
        netList.append(net);
    }
    else if(netList.isEmpty())
    {
        paramsMap[Dap::KeysParam::NODE_URL] = currentNodeUrl;
        auto networks = DapListNetworksResponse().getListNetworks(Dap::toParamMap(paramsMap));
        for(const auto& n : networks)
            netList.append(QString::fromStdString(n));
    }
    else
    {
        netList = paramsMap.value(Dap::KeysParam::NETWORK_LIST).toStringList();
    }

    QJsonArray arrPairs;

    for (const QString &net : netList)
    {
        QVariantMap request = {{Dap::KeysParam::NETWORK_NAME, net}
                               ,{Dap::KeysParam::NODE_URL, currentNodeUrl}};
        auto resultJson = DapXchangeTokenPairListRequest(operationContext()).requestToNode(Dap::toParamMap(request));
        auto resultStruct = DapRequestBase::getJsonResult(resultJson.get(), "DapGetXchangeTokenPair get pair list");

        QJsonDocument resultDoc_ = Dap::toQJsonDocument(resultStruct.result);
        if(!resultStruct.result)
        {
            qWarning() << "Result is null";
            continue;
        }
        QJsonArray level1 = resultDoc_.array();

        if(level1.isEmpty())
        {
            continue;
        }

        QJsonObject pairObject = level1[0].toObject();
        if(pairObject.isEmpty())
        {
            continue;
        }

        if(!pairObject.contains("tickers_pair"))
        {
            continue;
        }

        QJsonArray pairArray = pairObject["tickers_pair"].toArray();

        for(const auto& itemValue: pairArray)
        {
            QJsonObject item = itemValue.toObject();
            if(item.count() != 2)
            {
                continue;
            }
            if(!item.contains("ticker_1") || !item.contains("ticker_2"))
            {
                qWarning() << "[DapGetXchangeTokenPair] The keys for the tokens have been changed.";
                continue;
            }
            QJsonObject pair;

            QString token_1 = item.value("ticker_1").toString();
            QString token_2 = item.value("ticker_2").toString();
            pair.insert(Dap::KeysParam::TOKEN_FROM, token_1);
            pair.insert(Dap::KeysParam::TOKEN_TO, token_2);
            pair.insert(Dap::KeysParam::NETWORK_NAME,  net);
            arrPairs.append(pair);
        }
    }

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, arrPairs);

    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetXchangeTokenPair, "exchange")
