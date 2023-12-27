#include "DapGetXchangeTokenPriceAverage.h"
#include <QRandomGenerator>

DapGetXchangeTokenPriceAverage::DapGetXchangeTokenPriceAverage(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetXchangeTokenPriceAverage::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    // get average rate
    QVariant v_result = cmdList->getXchangeAverage(args);

    // if json :
    if(v_result.type() == QMetaType::QJsonDocument) {
        qWarning() << "NEED JSON PARSING";
        return QJsonObject();
    }

    // if string :
    QString result = v_result.toString();

    QRegularExpression regex(R"(Last price: ([0-9\.]+))");
    QRegularExpressionMatch match = regex.match(result);

    if(!match.hasMatch())
    {
        return QJsonDocument().toJson();
    }
    QString rate = match.captured(1);

    QJsonObject resultObj;
    resultObj.insert("token1",params[1]);
    resultObj.insert("token2",params[2]);
    resultObj.insert("network",params[0]);
    resultObj.insert("rate",rate);


    QJsonDocument docResult;
    docResult.setObject(std::move(resultObj));

    return docResult.toJson();
}
