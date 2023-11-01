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
    QStringList params = args.toStringList();

    if(params.first().isEmpty())
        return QVariant(QString("Error"));

    QStringList netList;

    if(params.first() == "all")
        netList = cmdList->getListNetworks();
    else
        netList.append(params.first());

    QJsonObject feeNetworks;

    for(const QString &net : qAsConst(netList))
    {
        QVariant v_result = cmdList->getFee(net);

        // check is it json
        QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
        if(jsonResult.isNull()) break;
        QJsonObject objResult = jsonResult.object();

        // json
        if(objResult["result"].isObject() || objResult["result"].isArray()) {
            qWarning() << "NEED JSON PARSING";

            break;
        }

        // string
        QString result = objResult["result"].toString();
        result.remove("\r"); // need only for cli mode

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

//            objValidator.insert("average_fee_coins", "0.05");
//            objValidator.insert("average_fee_datoshi", "50000000000000000");

            if(match.captured(12) == "0.0")
            {
                objValidator.insert("average_fee_coins", "0.05");
                objValidator.insert("average_fee_datoshi", "50000000000000000");
            }
            else
            {
                objValidator.insert("average_fee_coins", match.captured(12));
                objValidator.insert("average_fee_datoshi", match.captured(13));
            }

            objValidator.insert("median_fee_coins", match.captured(15));
            objValidator.insert("median_fee_datoshi", match.captured(16));

            objValidator.insert("fee_ticker", match.captured(17));
            objRes.insert("validator_fee", objValidator);

            feeNetworks.insert(net, objRes);
        }
    }

    if(!feeNetworks.isEmpty())
    {
        QJsonDocument resultDoc;
        resultDoc.setObject(feeNetworks);
        return resultDoc.toJson();
    }
    else
    {
        return QVariant(QString("Error"));
    }
}
