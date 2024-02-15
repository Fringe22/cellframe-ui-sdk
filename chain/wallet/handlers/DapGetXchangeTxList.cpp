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

    QJsonArray resultArray;

    for(const auto& net: cmdList->getListNetworks())
    {
        QString walletAddress = cmdList->getWalletAddress(net, params[0]);

        QString result = cmdList->getXchangeList(QStringList() << "GetOrdersPrivate" << net << walletAddress);

        QRegularExpression rx(R"(Hash: (.+)\n  Status: (\S+),  (\S+))", QRegularExpression::MultilineOption);
        QRegularExpressionMatchIterator itr = rx.globalMatch(result);
        while (itr.hasNext())
        {
            QRegularExpressionMatch match = itr.next();

            QJsonObject orderObj;
            orderObj.insert("hash", match.captured(1));
            orderObj.insert("status", match.captured(2));
            orderObj.insert("type", match.captured(3));
            resultArray.append(orderObj);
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
