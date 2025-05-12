#include "DapRunCmdCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/DapRunNodeCmdRequest.h"
#include "handlers/Requests/RequestValidator/DapRunToolCmdRequest.h"

DapRunCmdCommand::DapRunCmdCommand(const QString &asServicename, QObject *parent, const QString &asCliPath, const QString &asToolPath)
    : DapAbstractCommand(asServicename, parent, asCliPath, asToolPath)
    , m_sToolPath(asToolPath)
{

}

QVariant DapRunCmdCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    auto paramsMap = args.toMap();

    QVariant resultVariant;

    if (paramsMap.value(Dap::KeysParam::CONSOLE_MODE_KEY).toInt() > 0)
    {
        resultVariant = DapRunNodeCmdRequest().requestToNode(paramsMap);
    }
    else
    {
        resultVariant = DapRunToolCmdRequest().requestToNode(paramsMap);
    }

    QString result;
    if(paramsMap.value(Dap::KeysParam::CONSOLE_MODE_KEY).toInt() > 0)
    {
        auto respondDocument = QJsonDocument::fromJson(resultVariant.toByteArray());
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
        result = resultVariant.toString();
    }

    QJsonArray response;
    response.append(QJsonValue(paramsMap.value(Dap::KeysParam::COMMAND_KEY).toString()));
    response.append(QJsonValue(result));

    return response;
}

static DapWorkerAutoRegistrar<DapRunCmdCommand> reg("DapRunCmdCommand");
