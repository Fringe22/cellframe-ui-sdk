#include "DapNodeListCommand.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/Node/DapNodeListRequest.h"
#include "Factory/CommandRegistration.h"

DapNodeListCommand::DapNodeListCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapNodeListCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();

    QByteArray resultArray(Dap::toQJsonDocument(DapNodeListRequest(operationContext()).requestToNode(Dap::toParamMap(args.toMap()))).toJson());
    QString result(resultArray);

    QJsonObject resultObj;

    QRegularExpression regular(
        R"(([0-9A-Fa-f]{1,4}(::[0-9A-Fa-f]{1,4}){3})(\s+)(\b((?:\d{1,3}\.){3}\d{1,3})\b)(\s+)(\d{2,5})(\s+)(\w{3},\s\d{2}\s\w{3}\s\d{4}\s\d{2}:\d{2}:\d{2}\s[+-]\d{4}))", QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator matchItr = regular.globalMatch(result);

    if(matchItr.hasNext())
    {
        QJsonArray arr;

        while (matchItr.hasNext())
        {
            QRegularExpressionMatch match = matchItr.next();
            auto list = match.capturedTexts();
            QJsonObject obj;

            obj.insert("node address", match.captured(1));
            obj.insert("ipv4", match.captured(4));
            obj.insert("port", match.captured(7));
            obj.insert("date", match.captured(9));

            arr.append(obj);
        }

        resultObj.insert(RESULT_KEY, arr);
    }
    else
    {
        resultObj.insert(ERROR_KEY, result);
    }

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapNodeListCommand, "node")
