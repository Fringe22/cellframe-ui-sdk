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
    QStringList params = args.toStringList();

    qDebug() << "DapGetXchangeTxList::respondToClient";

    QString cmd = params[0];
    QString net = params[1];
    QString addr = params[2];
    QString timeFrom = params[3];
    QString timeTo = params[4];

    QString command = QString("%1 srv_xchange tx_list -net %2").arg(m_sCliPath).arg(net);

    if(cmd == "GetOrdersPrivate")
        command += QString(" -addr %1 ").arg(addr);

    if(timeFrom != "" && timeTo != "")
        command += QString(" -time_from %1 -time_to %2").arg(timeFrom).arg(timeTo);

    qDebug() << "command:" << command;
    QString result = requestToNode(command);

    QRegularExpression rx(R"(^hash: (.+)\norderHash: (.+)\nvalue1: (([0-9].+) ([A-Za-z]\S.+))\nvalue2: (([0-9].+) ([A-Za-z]\S.+)))", QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator itr = rx.globalMatch(result);

    QJsonArray arrOrders;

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

    QJsonDocument docResult;
    docResult.setArray(arrOrders);

    return docResult.toJson();
}
