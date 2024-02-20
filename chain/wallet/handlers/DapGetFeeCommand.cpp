#include "DapGetFeeCommand.h"

DapGetFeeCommand::DapGetFeeCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetFeeCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    if(params.first().isEmpty())
    {
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, QString("Error")}}));
        return resultDoc.toJson();
    }

    QStringList netList;

    if(params.first() == "all")
        netList = cmdList->getListNetworks();
    else
        netList.append(params.first());

    QJsonObject feeNetworks;

    for(const QString &net : qAsConst(netList))
    {
        QVariant v_result = cmdList->getFee(net);

        // if json :
        if(v_result.type() == QMetaType::QJsonDocument) {
            qWarning() << "NEED JSON PARSING";
            break;
        }

        // if string :
        QString result = v_result.toString();
        QJsonObject objRes;

        //TODO: need add serrvice fee, but it not completed

        QRegularExpression regular(
            R"(Fees on (.+) network:\n\t Network: (.+) \((.+)\) (.+) Addr: (.+)\nValidator fee: \n\t MIN: (.+) \((.+)\) (.+)\n\t MAX: (.+) \((.+)\) (.+)\n\t Average: (.+) \((.+)\) (.+) \n\t Median: (.+) \((.+)\) (.+) )");
        QRegularExpressionMatch match = regular.match(result);

//        qDebug()<< match.lastCapturedIndex();

        if(match.hasMatch() && match.lastCapturedIndex() == 17)
        {
            QJsonObject objNet;

            objNet.insert("fee_coins", match.captured(2));
            objNet.insert("fee_datoshi", match.captured(3));
            objNet.insert("fee_ticker", match.captured(4));
            objNet.insert("fee_addr", match.captured(5));

            objRes.insert("network_fee", objNet);

            QJsonObject objValidator;

            objValidator.insert("min_fee_coins", match.captured(6));
            objValidator.insert("min_fee_datoshi", match.captured(7));
            objValidator.insert("max_fee_coins", match.captured(9));
            objValidator.insert("max_fee_datoshi", match.captured(10));

            QString average_fee_coins = match.captured(12);
            objValidator.insert("average_fee_coins", average_fee_coins == "0.0" ? "0.05" : match.captured(12));
            objValidator.insert("average_fee_datoshi", average_fee_coins == "0.0" ? "50000000000000000" : match.captured(13));

            QString median_fee_coins = match.captured(15);
            objValidator.insert("median_fee_coins", median_fee_coins == "0.0" ? "0.05" : match.captured(15));
            objValidator.insert("median_fee_datoshi", median_fee_coins == "0.0" ? "50000000000000000" : match.captured(16));

            objValidator.insert("fee_ticker", match.captured(17));
            objRes.insert("validator_fee", objValidator);

            feeNetworks.insert(net, objRes);
        }
    }

    if(!feeNetworks.isEmpty())
    {
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, feeNetworks}}));
        return resultDoc.toJson();
    }
    else
    {
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, QString("Error")}}));
        return resultDoc.toJson();
    }
}

void DapGetFeeCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();

    if(replyObj[RESULT_KEY].isObject())
    {
        QJsonObject resultObj = replyObj[RESULT_KEY].toObject();
        QJsonDocument result(resultObj);
        emit serviceResponded(result.toJson());
    }
    else
    {
        QString resultStr = replyObj[RESULT_KEY].toString();
        emit serviceResponded(resultStr);
    }
}
