#include "DapXchangeAverageResponse.h"
// #include "CommandType.h"

DapXchangeAverageResponse::DapXchangeAverageResponse(QObject *parent)
    : DapXchangeAverageRequest(parent)
{}

DapXchangeAverageResponse::DapXchangeAverageResponse(const OperationContext& context, QObject *parent)
    : DapXchangeAverageRequest(context, parent)
{}

QPair<qint64, QString> DapXchangeAverageResponse::getXchangeAverage(const QVariantMap &a_params)
{
    auto nodeAverage = DapXchangeAverageRequest::requestToNode(a_params);

    auto resultStruct = getJsonResult(nodeAverage, "getXchangeAverage current rate");

    QPair<qint64, QString> resultPair{0, "0.0"} ;
    auto result = resultStruct.result;
    if(result.isNull())
    {
        // qWarning() << "";
        return resultPair;
    }
    QJsonArray level1 = result.toArray();

    if(level1.isEmpty())
    {
        return resultPair;
    }

    QJsonObject pairObject = level1[0].toObject();
    if(pairObject.isEmpty())
    {
        return resultPair;
    }

    if(pairObject.contains("errors"))
    {
        return resultPair;
    }
    if(!pairObject.contains("last_rate") || !pairObject.contains("last_rate_time"))
    {
        qWarning() << "[getXchangeAverage] Either the structure or the names of the keys have changed.";
        return resultPair;
    }
    QDateTime date = QDateTime::fromString(pairObject["last_rate_time"].toString(), Qt::RFC2822Date).toLocalTime();
    date.setTimeSpec(Qt::LocalTime);
    qint64 dateToSecs = date.toSecsSinceEpoch();
    resultPair.first = dateToSecs;
    resultPair.second = pairObject["last_rate"].toString();
    return resultPair;
}
