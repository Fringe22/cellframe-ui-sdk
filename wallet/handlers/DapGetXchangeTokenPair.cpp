#include "DapGetXchangeTokenPair.h"
#include "../DapTypes/DapCoin.h"

DapGetXchangeTokenPair::DapGetXchangeTokenPair(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetXchangeTokenPair::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString nodeMode = DapCommandList::getNodeMode(args);
    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QStringList netList;
    if(!net.isEmpty())
    {
        netList.append(net);
    }
    else if(netList.isEmpty())
    {
        netList = cmdList->getListNetworks(nodeMode);
    }
    else
    {
        netList = paramsMap.value(Dap::KeysParam::NETWORK_LIST).toStringList();
    }

    QJsonArray arrPairs;

    for (const QString &net : netList)
    {
        auto resultJson = cmdList->getXchangeTokenPairsList(net, nodeMode);
        auto resultStruct = cmdList->getJsonResult(resultJson, "DapGetXchangeTokenPair get pair list");

        auto result = resultStruct.result;
        if(result.isNull())
        {
            qWarning() << "Result is null";
            continue;
        }
        QJsonArray level1 = result.toArray();

        if(level1.isEmpty())
        {
            continue;
        }

        QJsonObject pairObject = level1[0].toObject();
        if(pairObject.isEmpty())
        {
            continue;
        }

        if(!pairObject.contains("TICKERS PAIR"))
        {
            continue;
        }

        QJsonArray pairArray = pairObject["TICKERS PAIR"].toArray();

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
            pair.insert(Dap::KeysParam::TOKEN_1, token_1);
            pair.insert(Dap::KeysParam::TOKEN_2, token_2);
            pair.insert(Dap::KeysParam::NETWORK_NAME,  net);
            arrPairs.append(pair);
        }
    }

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, arrPairs);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
}
