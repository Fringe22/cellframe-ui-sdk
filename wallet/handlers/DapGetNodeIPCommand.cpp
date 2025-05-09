#include "DapGetNodeIPCommand.h"
#include "handlers/Requests/RequestValidator/DapNodeListRequest.h"

DapGetNodeIPCommand::DapGetNodeIPCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}


/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetNodeIPCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeMode = DapCommandList::getNodeMode(args);

    auto nodeAddr = paramsMap.value(Dap::KeysParam::ADDR).toString();

    QJsonObject resultObj;

    QJsonArray nodeArray;
    if(!nodeAddr.isEmpty())
    {
        nodeArray.append(nodeAddr);
    }
    else
    {
        QJsonDocument doc = QJsonDocument::fromJson(paramsMap.value(Dap::KeysParam::JSON_ARRAY).toByteArray());
        if(doc.isArray())
        {
            nodeArray = doc.array();
        }
    }

    QString error;
    if(!nodeArray.isEmpty())
    {
        QByteArray resultArray(DapNodeListRequest().requestToNode(args.toMap()).toJsonDocument().toJson());
        QString result(resultArray);

        QMap<QString,QString> dumpInfo;
        QRegularExpression regular(
            R"(([0-9A-Fa-f]{1,4}(::[0-9A-Fa-f]{1,4}){3})(\s+)(\b((?:\d{1,3}\.){3}\d{1,3})\b)(\s+)(\d{2,5})(\s+)(\w{3},\s\d{2}\s\w{3}\s\d{4}\s\d{2}:\d{2}:\d{2}\s[+-]\d{4}))", QRegularExpression::MultilineOption);
        QRegularExpressionMatchIterator matchItr = regular.globalMatch(result);

        if(matchItr.hasNext())
        {
            while (matchItr.hasNext())
            {
                QRegularExpressionMatch match = matchItr.next();
                dumpInfo.insert(match.captured(1), match.captured(4));
            }
        }

        if(dumpInfo.isEmpty())
        {
            error = result;
        }

        if(nodeArray.size() == 1)
        {
            QString nodeAddr = nodeArray[0].toString();
            if(!nodeAddr.contains(QRegularExpression(R"(^([0-9A-Fa-f\:]{22}))")) || nodeAddr.size() != 22)
            {
                error = "Address node error: " + nodeAddr + ".";
            }
            else
            {
                if(dumpInfo.contains(nodeAddr))
                {
                    resultObj.insert(RESULT_KEY, QJsonObject({{nodeAddr, dumpInfo[nodeAddr]}}));
                }
                else
                {
                    resultObj.insert(RESULT_KEY, QJsonObject({{nodeAddr, "unknown ip"}}));
                }
            }
        }
        else
        {
            QJsonArray arrResult;
            for(const auto& value: nodeArray)
            {
                QString item = value.toString();
                if(dumpInfo.contains(item))
                {
                    arrResult.append(QJsonObject({{item, dumpInfo[item]}}));
                }
                else
                {
                    arrResult.append(QJsonObject({{item, "unknown ip"}}));
                }
            }
            resultObj.insert(RESULT_KEY, arrResult);
        }
    }
    else
    {
        error = "No nodes are specified.";
    }

    if(!error.isEmpty())
    {
        resultObj.insert(ERROR_KEY, error);
    }

    addWeb3Result(resultObj, args);
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}
