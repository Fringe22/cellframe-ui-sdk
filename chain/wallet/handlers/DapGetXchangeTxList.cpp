#include "DapGetXchangeTxList.h"

DapGetXchangeTxList::DapGetXchangeTxList(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetXchangeTxList::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    // params[0] = walletName
    // params[1] = timeFrom default empty
    // params[2] = timeTo default empty

    auto params = args.toStringList();
    QStringList netList = getListNetworks();
    
    QJsonArray resultArray;
    for(const auto& net: netList)
    {
        QString walletAddress = cmdList->getWalletAddress(net, params[0]).toString();

        QString result = cmdList->getXchangeList(QStringList() << "GetOrdersPrivate" << net << walletAddress).toString();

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
    resultObject.insert("walletName", params[0]);
    resultObject.insert("orderList", std::move(resultArray));

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObject}}));
    return resultDoc.toJson();
}

void DapGetXchangeTxList::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonObject resultObj = replyObj[RESULT_KEY].toObject();

    QJsonDocument resultDoc(resultObj);

    emit serviceResponded(resultDoc.toJson());
}
