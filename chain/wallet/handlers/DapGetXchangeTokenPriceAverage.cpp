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
    QJsonObject resultObj;
    QVariant v_result = cmdList->getXchangeAverage(args);

    if(v_result.type() == QMetaType::QJsonDocument) {
        // if json
        qWarning() << "NEED JSON PARSING";
        //TODO
    }
    else
    {
        // if string
        QString result = v_result.toString();

        QRegularExpression regex(R"(Last price: ([0-9\.]+))");
        QRegularExpressionMatch match = regex.match(result);

        if(!match.hasMatch())
        {
//            return QJsonDocument().toJson();
            QJsonDocument failDoc(QJsonObject({{RESULT_KEY, resultObj}}));
            return failDoc.toJson();
        }
        QString rate = match.captured(1);

        resultObj.insert("token1",params[1]);
        resultObj.insert("token2",params[2]);
        resultObj.insert("network",params[0]);
        resultObj.insert("rate",rate);
    }

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObj}}));
    return resultDoc.toJson();
}

void DapGetXchangeTokenPriceAverage::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonObject resultObj = replyObj[RESULT_KEY].toObject();

    QJsonDocument resultDoc(resultObj);

    emit serviceResponded(resultDoc.toJson());
}
