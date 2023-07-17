#include "DapGetXchangeTokenPair.h"

DapGetXchangeTokenPair::DapGetXchangeTokenPair(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetXchangeTokenPair::respondToClient(const QVariant &args)
{

    QStringList params = args.toStringList();

    qDebug() << "DapGetXchangeTokenPair::respondToClient" << args;

    QJsonArray arrPairs;

//    QStringList netlist;
    QString command;
    QString result;

    command = QString("%1 net list").arg(m_sCliPath);
    qDebug() << "command:" << command;
    result = requestToNode(command);
    qDebug() << "result:" << result.simplified();

    QStringList netlist;

    if (!result.contains("Socket connection err") &&
        result.contains("Networks:"))
    {
        result.remove(' ');
        result.remove('\r');
        result.remove('\t');
        result.remove("Networks:");
        if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
            netlist = result.split('\n', QString::SkipEmptyParts);
    }
    else
        qWarning() << "Net list ERROR! Result:" << result.simplified();

    QString tempResult;

    QString fullInfo = params[0];

    bool update = false;
    if (params[0] == "update" || params[1] == "update")
        update = true;

    for (QString net : netlist)
    {
        //TODO:: only subzero for debud. Node crash
//        if(net == "subzero")
        {
            command = QString("%1 srv_xchange token_pair -net %2 list all")
                    .arg(m_sCliPath).arg(net);

            qDebug() << "command:" << command;
            result = requestToNode(command);

            tempResult.append(result);

            qDebug() << "result:" << result.simplified();

            int index = result.indexOf("\n");

            QStringList pairs = result.mid(index+1).split(' ', QString::SkipEmptyParts);

//            qDebug() << "pairs:";

            for(auto p : pairs)
            {
                if (p.contains(":"))
                {
                    QStringList pair = p.split(":");
//                    qDebug() << pair;

                    QJsonObject orderObj;
                    orderObj.insert("token1", pair.first());
                    orderObj.insert("token2", pair.last());

                    if (fullInfo == "full_info")
                    {
                        command = QString("%1 srv_xchange token_pair -net %2 price average"
                                          " -token_from %3 -token_to %4")
                                .arg(m_sCliPath).arg(net)
                                .arg(pair.first()).arg(pair.last());

//                        qDebug() << "command:" << command;
                        result = requestToNode(command);

                        tempResult.append(result);
                        qDebug() << "result:" << result.simplified();


//                        QRegularExpression regex(R"([\d\.]+)");
                        QRegularExpression regex(R"(Last price: ([0-9\.]+))");
                        QRegularExpressionMatch match = regex.match(result);

//                        qDebug() << "rate" << match.captured(0);

                        orderObj.insert("rate", match.captured(1));

                        orderObj.insert("network",  net);

                        orderObj.insert("change", "0%");
                    }

//                    qDebug() << "orderObj" << orderObj;

                    arrPairs.append(orderObj);
                }
            }
        }
    }

//    qDebug() << "tempResult" << tempResult
//             << "lastResult" << lastResult;

    if ((tempResult != lastResult) || !update)
    {
        lastResult = tempResult;

//        qDebug() << "lastResult" << lastResult;

        QJsonDocument docResult;
        docResult.setArray(arrPairs);

        return docResult.toJson();
    }
    else
    {
//        qDebug() << "isEqual";

        return QVariant(QString("isEqual"));
    }
}
