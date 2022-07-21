#include "DapGetXchangeOrdersList.h"

DapGetXchangeOrdersList::DapGetXchangeOrdersList(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetXchangeOrdersList::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                              const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                              const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                              const QVariant &arg10)
{
    Q_UNUSED(arg1)
    Q_UNUSED(arg2)
    Q_UNUSED(arg3)
    Q_UNUSED(arg4)
    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    qDebug() << "DapGetXChangeOrdersList::respondToClient";

    QJsonArray array;

    QStringList netlist;
    QProcess process;
    QString command = QString("%1 net list").arg(m_sCliPath);

    qDebug() << "command:" << command;
    process.start(command);
    process.waitForFinished(-1);
    QString result = QString::fromLatin1(process.readAll());

    result.remove(' ');
    result.remove('\r');
    result.remove('\t');
    result.remove("Networks:");

    if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
        netlist = result.split('\n', QString::SkipEmptyParts);

    for (QString net : netlist)
    {
        QJsonObject obj;
        obj.insert("network", net);
        qDebug()<<net;
        QJsonArray arrTokens;

        QString command = QString("%1 srv_xchange orders -net %2").arg(m_sCliPath).arg(net);

        QProcess process;
        qDebug() << "command:" << command;
        process.start(command);
        process.waitForFinished(-1);
        QString result = QString::fromLatin1(process.readAll());


        qDebug()<< result;

        if(!result.contains("No orders found"))
        {
            result.remove("\r");
            QStringList list = result.split("\n", QString::SkipEmptyParts);
            for(auto l : list)
            {
                QJsonObject tokenObject;
//                QRegularExpression regex("(0x[A-F\\d]+)\\s(\\w+)\\s(\\w+)\\s(\\w+)\\s(\\w+)\\s([\\d\\.]+)\\s([\\d\\.]+)");
                QRegularExpression regex(R"(^orderHash:(.+) tokSel: (.+), netSel: (.+), tokBuy: (.+), netBuy: (.+), sell: (.+), buy: (.+) buy\/sell: (.+))");
                QRegularExpressionMatch match = regex.match(l);

                tokenObject.insert("order_hash", match.captured(1));
                tokenObject.insert("sell_token", match.captured(2));
                tokenObject.insert("sell_net", match.captured(3));
                tokenObject.insert("buy_token", match.captured(4));
                tokenObject.insert("buy_net", match.captured(5));
                tokenObject.insert("sell_amount", match.captured(6));
                tokenObject.insert("buy_amount", match.captured(7));
                tokenObject.insert("rate", match.captured(8));

                arrTokens.append(tokenObject);
            }

            obj.insert("orders", arrTokens);
            array.append(obj);
        }
    }

    QJsonDocument docResult;
    docResult.setArray(array);

    return docResult.toJson();
}
