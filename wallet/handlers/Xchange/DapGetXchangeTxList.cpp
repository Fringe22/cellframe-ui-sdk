#include "DapGetXchangeTxList.h"
#include "RequestValidator/Xchange/DapXchangeTxListRequest.h"
#include "Factory/CommandRegistration.h"
#include "DapRequestBoundary.h"

DapGetXchangeTxList::DapGetXchangeTxList(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetXchangeTxList::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    // Get nodeUrl from operation context
    QString currentNodeUrl = nodeUrl();
    QVariantMap walletAddresses = paramsMap[Dap::KeysParam::WALLET_ADDRESSES].toMap();
    QString walletName = paramsMap[Dap::KeysParam::WALLET_NAME].toString();
    // auto params = args.toStringList();
    QStringList netList = walletAddresses.keys();

    QJsonArray resultArray;
    for(const auto& net: std::as_const(netList))
    {
        QVariantMap request = {{Dap::KeysParam::WALLET_ADDRESS, walletAddresses[net].toString()}
                                ,{Dap::KeysParam::NETWORK_NAME, net}
                               ,{Dap::KeysParam::NODE_URL, currentNodeUrl}};

        auto resultJson = DapXchangeTxListRequest(operationContext()).requestToNode(Dap::toParamMap(request));
        auto resultStruct = DapRequestBase::getJsonResult(resultJson.get(), "DapGetXchangeTxList get list");

        QJsonDocument resultDoc = Dap::toQJsonDocument(resultStruct.result);
        if(resultDoc.isNull())
        {
            qWarning() << "[DapGetXchangeTxList] The result block is empty, possibly an error.";
            continue;
        }
        QJsonArray level1 = resultDoc.toArray();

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

        for(const auto& itemValue: std::as_const(transactions))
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

REGISTER_COMMAND_READ(DapGetXchangeTxList, "exchange")
