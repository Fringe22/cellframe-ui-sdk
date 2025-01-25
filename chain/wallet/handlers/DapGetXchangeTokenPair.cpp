#include "DapGetXchangeTokenPair.h"
#include "../DapTypes/DapCoin.h"

DapGetXchangeTokenPair::DapGetXchangeTokenPair(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetXchangeTokenPair::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString nodeMode = paramsMap[Dap::CommandParamKeys::NODE_MODE_KEY].toString();
    if(nodeMode.isEmpty()) nodeMode = Dap::NodeMode::LOCAL_MODE;
    QStringList netList = paramsMap[Dap::KeysParam::NETWORK_LIST].toStringList();

    QJsonArray arrPairs;
    // get list of networks

    QString tempResult;

    QString fullInfo = "full_info";

    for (const QString &net : netList)
    {
        QString result = cmdList->getXchangeTokenPairsList(net, nodeMode).toString();
        tempResult.append(result);

        int index = result.indexOf("\n");

        QStringList pairs = result.mid(index+1).split(' ', QString::SkipEmptyParts);
        for(const auto &p : pairs)
        {
            if (p.contains(":"))
            {
                QStringList pair = p.split(":");

                QJsonObject orderObj;
                orderObj.insert("token1", pair.first());
                orderObj.insert("token2", pair.last());

                if (fullInfo == "full_info")
                {
//                        QVariant cmdParams = QVariant::fromValue(QStringList{net, pair.first(), pair.last()});
//                        QVariant cmdParams2 = QVariant::fromValue(QStringList{net, pair.last(), pair.first()});

//                        auto getData = [&](const QVariant &args) ->QPair<QString, QString>
//                        {
//                            QVariant v_result = cmdList->getXchangeAverage(args);

//                            if(v_result.type() == QMetaType::QJsonDocument) {
//                                qWarning() << "NEED JSON PARSING";
//                                return {QString(), QString()};
//                            }

//                            QString result = v_result.toString();

//                            QRegularExpression regex(R"(Last rate: ([0-9\.]+) Last rate time: (.+) \(([0-9]+)\))");
//                            QRegularExpressionMatch match = regex.match(result);

//                            if(!match.hasMatch())
//                            {
//                                qWarning() << "The data output from the node has been changed.";
//                                return {QString(), QString()};
//                            }
//                            auto list = match.capturedTexts();
//                            QString rate = match.captured(1);
//                            QString time = match.captured(3);
//                            return {time, rate};
//                        };

//                        auto firstData = cmdList->getXchangeAverage(cmdParams);
//                        auto secondData = cmdList->getXchangeAverage(cmdParams2);
//                        if(firstData.second.isEmpty() || secondData.second.isEmpty())
//                        {
//                            continue;
//                        }

//                        qint64 firstTime = firstData.first;
//                        qint64 secondTime = secondData.first;

//                        QString rate;
//                        if(firstTime > secondTime)
//                        {
//                            rate = firstData.second;
//                        }
//                        else
//                        {
//                            if(secondData.second == "0.0")
//                            {
//                                rate = secondData.second;
//                            }
//                            else
//                            {
//                                QRegularExpression regex(R"((\d+\.\d+))");
//                                QRegularExpressionMatch match = regex.match(secondData.second);

//                                if(!match.hasMatch())
//                                {
//                                    qWarning() << "Problems with the number : " << secondData.second;
//                                    rate = "1.0";
//                                }
//                                else
//                                {
//                                    Dap::Coin oneVal = QString("1.0");
//                                    Dap::Coin priceVal = secondData.second;
//                                    rate = (oneVal/priceVal).toCoinsString();
//                                }
//                            }
//                        }
                    orderObj.insert("rate", "-");

                    orderObj.insert("network",  net);

                    orderObj.insert("change", "0%");
                }

                arrPairs.append(orderObj);
            }
        }

    }

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, arrPairs}}));
    return resultDoc.toJson();
}
