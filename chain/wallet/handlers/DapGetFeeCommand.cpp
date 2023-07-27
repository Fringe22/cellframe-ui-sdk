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

    QString command = QString("%1 net -net %2 get fee").arg(CLI_PATH).arg(params[0]);
    QString result = requestToNode(command).remove("\r");

    QJsonDocument docResult;
    QJsonObject objRes;

    //TODO: need add serrvice fee, but it not completed

    QRegularExpression regular(
        R"(Fees on (.+) network:\n\t Network: (.+) \((.+)\) (.+) Addr: (.+)\nValidator fee: \n\t MIN: (.+) \((.+)\) (.+)\n\t MAX: (.+) \((.+)\) (.+)\n\t Average: (.+) \((.+)\) (.+) )");
    QRegularExpressionMatch match = regular.match(result);

    objRes.insert("network", params[0]);
    qDebug()<< match.lastCapturedIndex();

    if(match.hasMatch() && match.lastCapturedIndex() == 14)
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

        objValidator.insert("fee_ticker", match.captured(14));

        objRes.insert("validator_fee", objValidator);

        docResult.setObject(objRes);
        return docResult.toJson();
    }
    else
    {
        return QVariant(QString("Error"));
    }
}
