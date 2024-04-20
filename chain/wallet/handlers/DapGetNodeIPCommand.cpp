#include "DapGetNodeIPCommand.h"

DapGetNodeIPCommand::DapGetNodeIPCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}


/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetNodeIPCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    auto net = params[0];
    auto nodeAddr = params[1];

    QJsonObject resultObj;

    if(!nodeAddr.isEmpty())
    {
        auto result = cmdList->nodeDumpCommand(net).toString();

        QRegularExpression regular(
            R"(^(\b(?:[0-9A-Fa-f]{4}::){3}[0-9A-Fa-f]{4})(\s*)(\S*)(\s*)(\S*)(\s*)(\S*)(\s*)(.+)   )", QRegularExpression::MultilineOption);
        QRegularExpressionMatchIterator matchItr = regular.globalMatch(result);

        QJsonObject obj;
        bool flag = false;
        if(matchItr.hasNext())
        {
            while (matchItr.hasNext())
            {
                QRegularExpressionMatch match = matchItr.next();

                if(match.captured(1) == nodeAddr)
                {
                    obj.insert(nodeAddr, match.captured(3));
                    flag = true;
                    break;
                }
            }
            if(!flag)
                obj.insert(nodeAddr, "unknown ip");

            resultObj.insert(RESULT_KEY, obj);
        }
        else
        {
            resultObj.insert(ERROR_KEY, result);
        }
    }
    else
    {

        QJsonDocument doc = QJsonDocument::fromJson(params[2].toLatin1());
        if(doc.isArray())
        {
            auto result = cmdList->nodeDumpCommand(net).toString();

            QJsonArray arr = doc.array();
            QJsonArray arrResult;

            for(const auto &arrItem : qAsConst(arr))
            {
                QRegularExpression regular(
                    R"(^(\b(?:[0-9A-Fa-f]{4}::){3}[0-9A-Fa-f]{4})(\s*)(\S*)(\s*)(\S*)(\s*)(\S*)(\s*)(.+)   )", QRegularExpression::MultilineOption);
                QRegularExpressionMatchIterator matchItr = regular.globalMatch(result);

                QString addr = arrItem.toString();
                bool flag = false;
                QJsonObject obj;

                if(matchItr.hasNext())
                {
                    while (matchItr.hasNext())
                    {
                        QRegularExpressionMatch match = matchItr.next();

                        if(match.captured(1) == addr)
                        {
                            obj.insert(addr, match.captured(3));
                            flag = true;
                            break;
                        }
                    }
                    if(!flag)
                        obj.insert(addr, "unknown ip");

                    arrResult.append(obj);
                }
            }
            if(arrResult.count())
                resultObj.insert(RESULT_KEY, arrResult);
            else
                resultObj.insert(ERROR_KEY, result);
        }
        else
        {
            resultObj.insert(ERROR_KEY, "Unknown request data: " + params[2]);
        }
    }

    addWeb3Result(resultObj, args);
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}
