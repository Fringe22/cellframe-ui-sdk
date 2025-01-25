#include "DapGetXchangeTxList.h"

DapGetXchangeTxList::DapGetXchangeTxList(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetXchangeTxList::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString nodeMode = paramsMap[Dap::CommandParamKeys::NODE_MODE_KEY].toString();
    if(nodeMode.isEmpty()) nodeMode = Dap::NodeMode::LOCAL_MODE;
    QVariantMap walletAddresses = paramsMap[Dap::KeysParam::WALLET_ADDRESSES].toMap();
    QString walletName = paramsMap[Dap::KeysParam::WALLET_NAME].toString();
    // auto params = args.toStringList();
    QStringList netList = walletAddresses.keys();

    QJsonArray resultArray;
    for(const auto& net: netList)
    {
        QVariantMap request = {{Dap::KeysParam::WALLET_ADDRESS, walletAddresses[net].toString()}
                                ,{Dap::KeysParam::NETWORK_NAME, net}
                               ,{Dap::CommandParamKeys::NODE_MODE_KEY, nodeMode}};

        QString result = cmdList->getXchangeList(request).toString();

        auto list = result.split('\n');

        QString hash, status, type;

        for(QString& str: list)
        {
            //str = str.trimmed();
            if(str.contains("Hash:"))
            {
                auto tmpList = str.split(":");

                hash = tmpList[1].trimmed();
            }
            else if(str.contains("Status:"))
            {
                if(hash.isEmpty())
                {
                    qWarning() << "The hash is empty, apparently there have been some changes in the output of the node.";
                    continue;
                }
                auto tmpList = str.split(",");
                auto statusList = tmpList[0].split(":");
                QJsonObject orderObj;
                orderObj.insert("hash", hash);
                orderObj.insert("status", statusList[1].trimmed());

                auto typeList = tmpList[1].trimmed().split(" ");

                orderObj.insert("type", typeList[0].trimmed());
                resultArray.append(orderObj);
                hash.clear();
            }
            else if(str.trimmed().isEmpty())
            {
                hash.clear();
            }
        }
    }

    QJsonObject resultObject;
    resultObject.insert("walletName", walletName);
    resultObject.insert("orderList", std::move(resultArray));

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObject}}));
    return resultDoc.toJson();
}

