#include "DapGetXchangeTxList.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/Xchange/DapXchangeTxListRequest.h"

DapGetXchangeTxList::DapGetXchangeTxList(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetXchangeTxList::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    QVariantMap walletAddresses = paramsMap[Dap::KeysParam::WALLET_ADDRESSES].toMap();
    QString walletName = paramsMap[Dap::KeysParam::WALLET_NAME].toString();
    // auto params = args.toStringList();
    QStringList netList = walletAddresses.keys();

    QJsonArray resultArray;
    for(const auto& net: netList)
    {
        QVariantMap request = {{Dap::KeysParam::WALLET_ADDRESS, walletAddresses[net].toString()}
                                ,{Dap::KeysParam::NETWORK_NAME, net}
                               ,{Dap::KeysParam::NODE_URL, nodeUrl}};

        auto resultJson = DapXchangeTxListRequest().requestToNode(request);
        auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapGetXchangeTxList get list");

        auto result = resultStruct.result;
        if(result.isNull())
        {
            qWarning() << "[DapGetXchangeTxList] The result block is empty, possibly an error.";
            continue;
        }
        QJsonArray level1 = result.toArray();

        if(level1.isEmpty())
        {
            qWarning() << "[DapGetXchangeTxList] The data attachment level has probably been changed.";
            continue;
        }

        QJsonObject resultObject = level1[0].toObject();
        if(resultObject.isEmpty())
        {
            qWarning() << "[DapGetXchangeTxList] An empty object was received";
            continue;
        }

        if(!resultObject.contains("transactions"))
        {
            qWarning() << "[DapGetXchangeTxList] transactions notfound";
            continue;
        }
        QJsonArray transactions = resultObject.value("transactions").toArray();

        for(const auto& itemValue: transactions)
        {
            QJsonObject item = itemValue.toObject();
            if(!item.contains("hash"))
            {
                continue;
            }
            QJsonObject hashObject{{"hash", item.value("hash").toString()}};
            resultArray.append(hashObject);
        }
    }

    QJsonObject resultObject;
    resultObject.insert("walletName", walletName);
    resultObject.insert("orderList", std::move(resultArray));

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObject}}));
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapGetXchangeTxList> reg("DapGetXchangeTxList");
