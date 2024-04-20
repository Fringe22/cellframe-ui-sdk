#include "DapNodeDumpCommand.h"

DapNodeDumpCommand::DapNodeDumpCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}


/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapNodeDumpCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();
    auto net = params[0];

    auto result = cmdList->nodeDumpCommand(net).toString();

    QJsonObject resultObj;

    QRegularExpression regular(
        R"(^(\b(?:[0-9A-Fa-f]{4}::){3}[0-9A-Fa-f]{4})(\s*)(\S*)(\s*)(\S*)(\s*)(\S*)(\s*)(.+)   )", QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator matchItr = regular.globalMatch(result);

    if(matchItr.hasNext())
    {
        QJsonArray arr;

        while (matchItr.hasNext())
        {
            QRegularExpressionMatch match = matchItr.next();
            QJsonObject obj;

            obj.insert("node address", match.captured(1));
            obj.insert("ipv4", match.captured(3));
            obj.insert("port", match.captured(5));
            obj.insert("pinner", match.captured(7));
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
