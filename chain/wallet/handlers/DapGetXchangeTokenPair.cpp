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
    DapAbstractCommand::respondToClient(args);
    qDebug() << "args " << args;

    QStringList params = args.toStringList();


    QJsonArray arrPairs;
    // get list of networks
    QStringList netlist = cmdList->getListNetworks();

    QString tempResult;

    QString fullInfo = params[0];

    bool update = false;
    if (params[0] == "update" || params[1] == "update")
        update = true;

    for (const QString &net : netlist)
    {
        //TODO:: only subzero for debud. Node crash
//        if(net == "subzero")
        {
            // get list of xchange token pairs
            QVariant v_result = cmdList->getXchangeTokenPairsList(net);

            // if json :
            if(v_result.type() == QMetaType::QJsonDocument) {
                qWarning() << "NEED JSON PARSING";
                break;
            }

            // if string :
            QString result = v_result.toString();
            tempResult.append(result);

//            qDebug() << "result:" << result.simplified();

            int index = result.indexOf("\n");

            QStringList pairs = result.mid(index+1).split(' ', QString::SkipEmptyParts);
//          qDebug() << "pairs:";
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
                        // get average rate
                        QVariant cmdParams = QVariant::fromValue(QStringList{net, pair.first(), pair.last(), "", ""});
                        QVariant v_res = cmdList->getXchangeAverage(cmdParams); // 3 args

                        // if json :
                        if(v_res.type() == QMetaType::QJsonDocument) {
                            qWarning() << "NEED JSON PARSING";
                            break;
                        }

                        // if string :
                        result = v_res.toString();
                        tempResult.append(result);
                        /// TODO: Causes redundancy of logs but there may be a need in the future
                        // qDebug() << "result:" << result.simplified();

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

    // if ((tempResult != lastResult) || !update)
    // {
        // lastResult = tempResult;

//        qDebug() << "lastResult" << lastResult;

        QJsonDocument docResult;
        docResult.setArray(std::move(arrPairs));

        return docResult.toJson();
//     }
//     else
//     {
// //        qDebug() << "isEqual";

//         return QVariant(QString("isEqual"));
//     }
}
