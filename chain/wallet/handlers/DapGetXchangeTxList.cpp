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
    QJsonDocument docResult;
    QJsonArray arrOrders;

    // get list of exchange transactions
    QVariant v_result = cmdList->getXchangeList(args);

    // check is it json
    QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
    if(jsonResult.isNull()) return docResult.toJson();
    QJsonObject objResult = jsonResult.object();

    // json:
    if(objResult["result"].isObject() || objResult["result"].isArray()) {
        qWarning() << "NEED JSON PARSING";

        docResult.setArray(arrOrders);
        return docResult.toJson();
    }

    // string
    QString result = objResult["result"].toString();

    QRegularExpression rx(R"(^hash: (.+)\norderHash: (.+)\nvalue1: (([0-9].+) ([A-Za-z]\S.+))\nvalue2: (([0-9].+) ([A-Za-z]\S.+)))", QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator itr = rx.globalMatch(result);

    while (itr.hasNext())
    {
        QRegularExpressionMatch match = itr.next();

        QJsonObject orderObj;
        orderObj.insert("tx_hash", match.captured(1));
        orderObj.insert("order_hash", match.captured(2));
        orderObj.insert("value1", match.captured(4));
        orderObj.insert("token1", match.captured(5));
        orderObj.insert("value2", match.captured(7));
        orderObj.insert("token2", match.captured(8));
        arrOrders.append(orderObj);
    }

    docResult.setArray(arrOrders);
    return docResult.toJson();
}
