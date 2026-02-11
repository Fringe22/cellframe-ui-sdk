#include "DapRunCmdCommand.h"
#include "Factory/DapWorkerFactory.h"
#include "RequestValidator/DapRunNodeCmdRequest.h"

DapRunCmdCommand::DapRunCmdCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapRunCmdCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    auto paramsMap = args.toMap();

    QVariant resultVariant;

    // Always use JSON-RPC (DapRunNodeCmdRequest) — RPC responses
    // are the same regardless of remote/local mode.
    resultVariant = DapRunNodeCmdRequest().requestToNode(paramsMap);

    QString result;
    {
        auto respondDocument = QJsonDocument::fromJson(resultVariant.toByteArray());
        auto respondObject = respondDocument.object();

        if(respondObject.contains(Dap::JsonKeys::RESULT_KEY))
        {
            auto resultValue = respondObject.value(Dap::JsonKeys::RESULT_KEY);

            // Check for JSON-RPC errors in the result array
            // Node returns errors as: [{"errors":[{"code":-1,"message":"Command X is restricted"}]}]
            if(resultValue.isArray())
            {
                QJsonArray resultArray = resultValue.toArray();
                bool hasErrors = false;
                QStringList errorMessages;

                for (const QJsonValue &item : resultArray)
                {
                    if (item.isObject())
                    {
                        QJsonObject itemObj = item.toObject();
                        if (itemObj.contains("errors") && itemObj["errors"].isArray())
                        {
                            QJsonArray errorsArray = itemObj["errors"].toArray();
                            for (const QJsonValue &err : errorsArray)
                            {
                                if (err.isObject())
                                {
                                    QJsonObject errObj = err.toObject();
                                    QString msg = errObj.value("message").toString();
                                    if (!msg.isEmpty())
                                    {
                                        errorMessages.append(msg);
                                        hasErrors = true;
                                    }
                                }
                            }
                        }
                    }
                }

                if (hasErrors)
                {
                    result = errorMessages.join("\n");
                }
                else
                {
                    result = QJsonDocument(resultArray).toJson(QJsonDocument::Indented);
                    result.remove('[');
                    result.remove(']');
                    result.remove('(');
                    result.remove(')');
                    result.remove('{');
                    result.remove('}');
                    result = result.trimmed();
                }
            }
            else if(resultValue.isObject())
            {
                result = QJsonDocument(resultValue.toObject()).toJson(QJsonDocument::Indented);
                result.remove('[');
                result.remove(']');
                result.remove('(');
                result.remove(')');
                result.remove('{');
                result.remove('}');
                result = result.trimmed();
            }
            else if(resultValue.isString())
                result = resultValue.toString().toUtf8();
            else
            {
                result = QByteArray();
                qWarning()<<"Unknown result type";
            }
        }
        else
        {
            result = QJsonDocument(respondObject).toJson(QJsonDocument::Indented);
            result.remove('[');
            result.remove(']');
            result.remove('(');
            result.remove(')');
            result.remove('{');
            result.remove('}');
            result = result.trimmed();
        }

        if(paramsMap.contains(Dap::KeysParam::IS_CONSOLE_KEY) && result.size() > 14000)
        {
            result.remove(0, result.size() - 14000);
        }
    }

    QJsonArray response;
    response.append(QJsonValue(paramsMap.value(Dap::KeysParam::COMMAND_KEY).toString()));
    response.append(QJsonValue(result));

    return response;
}

void DapRunCmdCommand::forceStopAllOperations() 
{
    // Stop all console command operations during shutdown
    qDebug() << "[DapRunCmdCommand] Force stopping all operations due to shutdown";
    
    // Set shutdown flag from base class
    DapAbstractCommand::forceStopAllOperations();
    
    // Additional cleanup specific to console commands if needed
    // For now, just ensure we don't start new operations
}
