#include "DapRunCmdCommand.h"
#include "DapRequestBoundary.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/DapRunNodeCmdRequest.h"
#include "RequestValidator/DapRunToolCmdRequest.h"

DapRunCmdCommand::DapRunCmdCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapRunCmdCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    auto paramsMap = args.toMap();

    QVariant resultVariant;

    if (paramsMap.value(Dap::KeysParam::CONSOLE_MODE_KEY).toInt() > 0)
    {
        resultVariant = Dap::toQVariant(DapRunNodeCmdRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap)));
    }
    else
    {
        resultVariant = Dap::toQVariant(DapRunToolCmdRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap)));
    }

    QString result;
    if(paramsMap.value(Dap::KeysParam::CONSOLE_MODE_KEY).toInt() > 0)
    {
        auto respondDocument = resultVariant.toJsonDocument();
        auto respondObject = respondDocument.object();

        if(respondObject.contains(Dap::JsonKeys::RESULT_KEY))
        {
            auto resultValue = respondObject.value(Dap::JsonKeys::RESULT_KEY);
            if(resultValue.isObject())
                result = QJsonDocument(resultValue.toObject()).toJson(QJsonDocument::Indented);
            else if(resultValue.isArray())
                result = QJsonDocument(resultValue.toArray()).toJson(QJsonDocument::Indented);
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
        }

        result.remove('[');
        result.remove(']');
        result.remove('(');
        result.remove(')');
        result.remove('{');
        result.remove('}');
        result = result.trimmed();

        if(paramsMap.contains(Dap::KeysParam::IS_CONSOLE_KEY) && result.size() > 14000)
        {
            result.remove(0, result.size() - 14000);
        }
    }
    else
    {
        result = QString(resultVariant.toJsonDocument().toJson());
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

REGISTER_COMMAND_READ(DapRunCmdCommand, "general")
