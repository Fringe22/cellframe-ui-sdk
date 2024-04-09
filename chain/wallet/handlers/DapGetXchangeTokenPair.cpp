#include "DapGetXchangeTokenPair.h"
#include "../DapTypes/DapCoin.h"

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
    QString error;
    QStringList netlist = cmdList->getListNetworks(error);

    QString tempResult;

    QString fullInfo = params[0];

    bool update = false;
    if (params[0] == "update" || params[1] == "update")
        update = true;

    for (const QString &net : netlist)
    {
        {
            // get list of xchange token pairs
            QVariant v_result = cmdList->getXchangeTokenPairsList(net);

            // if json :
            if(v_result.type() == QMetaType::QJsonDocument) {
                qWarning() << "NEED JSON PARSING";
                break;
            }

            QString result = v_result.toString();
            tempResult.append(result);

            int index = result.indexOf("\n");

            QStringList pairs = result.mid(index+1).split(' ', QString::SkipEmptyParts);
            for(auto p : pairs)
            {
                if (p.contains(":"))
                {
                    QStringList pair = p.split(":");

                    QJsonObject orderObj;
                    orderObj.insert("token1", pair.first());
                    orderObj.insert("token2", pair.last());

                    if (fullInfo == "full_info")
                    {
                        QVariant cmdParams = QVariant::fromValue(QStringList{net, pair.first(), pair.last()});
                        QVariant cmdParams2 = QVariant::fromValue(QStringList{net, pair.last(), pair.first()});

                        auto getData = [&](const QVariant &args) ->QPair<QString, QString>
                        {
                            QVariant v_result = cmdList->getXchangeAverage(args);

                            if(v_result.type() == QMetaType::QJsonDocument) {
                                qWarning() << "NEED JSON PARSING";
                                return {QString(), QString()};
                            }

                            QString result = v_result.toString();

                            QRegularExpression regex(R"(Last rate: ([0-9\.]+) Last rate time: (.+) \(([0-9]+)\))");
                            QRegularExpressionMatch match = regex.match(result);

                            if(!match.hasMatch())
                            {
                                qWarning() << "The data output from the node has been changed.";
                                return {QString(), QString()};
                            }
                            auto list = match.capturedTexts();
                            QString rate = match.captured(1);
                            QString time = match.captured(3);
                            return {time, rate};
                        };

                        auto firstData = getData(cmdParams);
                        auto secondData = getData(cmdParams2);
                        if(firstData.first.isEmpty() || firstData.second.isEmpty()
                            || secondData.first.isEmpty() || secondData.second.isEmpty())
                        {
                            return QJsonDocument();
                        }

                        qint64 firstTime = firstData.first.toLongLong();
                        qint64 secondTime = secondData.first.toLongLong();

                        QString rate;
                        if(firstTime > secondTime)
                        {
                            rate = firstData.second;
                        }
                        else
                        {
                            if(secondData.second == "0.0")
                            {
                                rate = secondData.second;
                            }
                            else
                            {
                                QRegularExpression regex(R"((\d+\.\d+))");
                                QRegularExpressionMatch match = regex.match(secondData.second);

                                if(!match.hasMatch())
                                {
                                    qWarning() << "Problems with the number : " << secondData.second;
                                    rate = "1.0";
                                }
                                else
                                {
                                    Dap::Coin oneVal = QString("1.0");
                                    Dap::Coin priceVal = secondData.second;
                                    rate = (oneVal/priceVal).toCoinsString();
                                }
                            }
                        }
                        orderObj.insert("rate", rate);

                        orderObj.insert("network",  net);

                        orderObj.insert("change", "0%");
                    }

                    arrPairs.append(orderObj);
                }
            }
        }
    }

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, arrPairs}}));
    return resultDoc.toJson();
}

void DapGetXchangeTokenPair::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonArray resultArr = replyObj[RESULT_KEY].toArray();

    QJsonDocument resultDoc(std::move(resultArr));

    emit serviceResponded(resultDoc.toJson());
}
