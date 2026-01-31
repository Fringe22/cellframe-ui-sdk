#include "DapGetNodeIPResponse.h"
#include <QRegularExpression>

DapGetNodeIPResponse::DapGetNodeIPResponse(QObject *parent)
    : DapNodeListRequest(parent)
{}

DapGetNodeIPResponse::DapGetNodeIPResponse(const OperationContext& context, QObject *parent)
    : DapNodeListRequest(context, parent)
{}

QMap<QString, QPair<QString, int>> DapGetNodeIPResponse::getNodeIPs(const QVariantMap &a_params)
{
    QMap<QString, QPair<QString, int>> result;

    auto respondVar = DapNodeListRequest::requestToNode(a_params);

    // Get raw result as string for regex parsing
    QByteArray resultArray(respondVar.toJsonDocument().toJson());
    QString resultStr(resultArray);

    if(resultStr.isEmpty())
    {
        qWarning() << "[DapGetNodeIPResponse] Empty response from node list";
        return result;
    }

    // Regex pattern to match: nodeAddr IP port timestamp
    // Example: ABCD::1234::5678::90EF  192.168.1.1  8079  Wed, 01 Jan 2025 12:00:00 +0000
    QRegularExpression regular(
        R"(([0-9A-Fa-f]{1,4}(::[0-9A-Fa-f]{1,4}){3})(\s+)(\b((?:\d{1,3}\.){3}\d{1,3})\b)(\s+)(\d{2,5})(\s+)(\w{3},\s\d{2}\s\w{3}\s\d{4}\s\d{2}:\d{2}:\d{2}\s[+-]\d{4}))",
        QRegularExpression::MultilineOption);

    QRegularExpressionMatchIterator matchItr = regular.globalMatch(resultStr);

    while(matchItr.hasNext())
    {
        QRegularExpressionMatch match = matchItr.next();
        QString nodeAddr = match.captured(1);
        QString ip = match.captured(4);
        int port = match.captured(7).toInt();

        result.insert(nodeAddr, qMakePair(ip, port));
    }

    if(result.isEmpty())
    {
        qWarning() << "[DapGetNodeIPResponse] No valid node entries found in response";
    }

    return result;
}


