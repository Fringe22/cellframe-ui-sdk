#include "DapGetXchangeTxList.h"

DapGetXchangeTxList::DapGetXchangeTxList(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetXchangeTxList::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                              const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                              const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                              const QVariant &arg10)
{

    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    qDebug() << "DapGetXchangeTxList::respondToClient";

    QString cmd = arg1.toString();
    QString net = arg2.toString();
    QString addr = arg3.toString();
    QString timeFrom = arg4.toString();
    QString timeTo = arg5.toString();

    QString command = QString("%1 srv_xchange tx_list -net %2").arg(m_sCliPath).arg(net);

    QProcess process;

    if(cmd != "")
    {
        if(cmd == "GetOpenOrdersPrivate")
            command += QString(" -addr %1 -status open").arg(addr);
        else if(cmd == "GetClosedOrdersPrivate")
            command += QString(" -addr %1 -status closed").arg(addr);
        else if(cmd == "GetOpenOrders")
            command += QString(" -status open");
    }

    if(timeFrom != "" && timeTo != "")
        command += QString(" -time_from %1 -time_to %2").arg(timeFrom).arg(timeTo);


    qDebug() << "command:" << command;
    process.start(command);
    process.waitForFinished(-1);
    QString result = QString::fromLatin1(process.readAll());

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
