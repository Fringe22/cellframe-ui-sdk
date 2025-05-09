#include "DapNodeListCommand.h"
#include "handlers/Requests/RequestValidator/DapNodeListRequest.h"

DapNodeListCommand::DapNodeListCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}


/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapNodeListCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeMode = DapCommandList::getNodeMode(args);

    QByteArray resultArray(DapNodeListRequest().requestToNode(args.toMap()).toJsonDocument().toJson());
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

    addWeb3Result(resultObj, args);
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}
