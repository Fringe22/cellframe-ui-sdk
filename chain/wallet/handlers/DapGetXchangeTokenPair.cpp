#include "DapGetXchangeTokenPair.h"

DapGetXchangeTokenPair::DapGetXchangeTokenPair(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetXchangeTokenPair::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                              const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                              const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                              const QVariant &arg10)
{

    Q_UNUSED(arg2)
    Q_UNUSED(arg3)
    Q_UNUSED(arg4)
    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    qDebug() << "DapGetXchangeTokenPair::respondToClient";

    QJsonArray arrPairs;

//    QStringList netlist;
    QProcess process;
    QString command;
    QString result;

    command = QString("%1 net list").arg(m_sCliPath);
    qDebug() << "command:" << command;
    process.start(command);
    process.waitForFinished(-1);
    result = QString::fromLatin1(process.readAll());
    qDebug() << "result:" << result;

    result.remove(' ');
    result.remove('\r');
    result.remove('\t');
    result.remove("Networks:");

    QStringList netlist;
    if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
        netlist = result.split('\n', QString::SkipEmptyParts);

    QString tempResult;
    QString fullInfo = arg1.toString();

    bool update = false;
    if (arg1.toString() == "update" || arg2.toString() == "update")
        update = true;

    for (QString net : netlist)
    {
        //TODO:: only subzero for debud. Node crash
//        if(net == "subzero")
        {
            command = QString("%1 srv_xchange token_pair -net %2 list all")
                    .arg(m_sCliPath).arg(net);

            QProcess process;

            qDebug() << "command:" << command;
            process.start(command);
            process.waitForFinished(-1);
            result = QString::fromLatin1(process.readAll());

            tempResult.append(result);

//            qDebug() << "result:" << result;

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
                        process.start(command);
                        process.waitForFinished(-1);
                        result = QString::fromLatin1(process.readAll());

                        tempResult.append(result);
//                        qDebug() << "result:" << result;


//                        QRegularExpression regex(R"([\d\.]+)");
                        QRegularExpression regex(R"(Last price: ([0-9\.]+))");
                        QRegularExpressionMatch match = regex.match(result);

//                        qDebug() << "rate" << match.captured(0);

                        orderObj.insert("rate", match.captured(1));

                        orderObj.insert("network",  net);

                        orderObj.insert("change", "0%");
                    }

                    arrPairs.append(orderObj);
                }
            }
        }
    }

//    qDebug() << "tempResult" << tempResult
//             << "lastResult" << lastResult;

    if (tempResult != lastResult || !update)
    {
        lastResult = tempResult;

        qDebug() << "lastResult" << lastResult;

        QJsonDocument docResult;
        docResult.setArray(arrPairs);

        return docResult.toJson();
    }
    else
    {
        qDebug() << "isEqual";

        return QVariant(QString("isEqual"));
    }
}
