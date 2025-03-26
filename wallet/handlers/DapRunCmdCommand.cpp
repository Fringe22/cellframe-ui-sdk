#include "DapRunCmdCommand.h"

DapRunCmdCommand::DapRunCmdCommand(const QString &asServicename, QObject *parent, const QString &asCliPath, const QString &asToolPath)
    : DapAbstractCommand(asServicename, parent, asCliPath, asToolPath)
    , m_sToolPath(asToolPath)
{

}

QVariant DapRunCmdCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    auto paramsMap = args.toMap();

    QVariant resultVariant = cmdList->runCmd(args);
    QString result;
    if(paramsMap.value(Dap::KeysParam::CONSOLE_MODE_KEY).toInt() > 0)
    {
        auto respondDocument = QJsonDocument::fromJson(resultVariant.toByteArray());
        auto respondObject = respondDocument.object();
        QJsonDocument resultDocument;
        if(!respondObject.contains(Dap::JsonKeys::RESULT_KEY))
        {
            resultDocument.setObject(respondObject);
        }
        else
        {
            auto resultValue = respondObject.value(Dap::JsonKeys::RESULT_KEY);
            if(resultValue.isObject())
            {
                resultDocument.setObject(resultValue.toObject());
            }
            else
            {
                resultDocument.setArray(resultValue.toArray());
            }
        }

        if(!resultDocument.isNull())
        {
            result = resultDocument.toJson(QJsonDocument::Indented);
        }

        result.remove('[');
        result.remove(']');
        result.remove('(');
        result.remove(')');
        result.remove('{');
        result.remove('}');
        result = result.trimmed();

        if(paramsMap.contains(Dap::KeysParam::IS_CONSOLE_KEY))
        {
            if(result.size() > 14000)
            {
                int deleteLen = result.size() - 14000;
                result.remove(0,deleteLen);
            }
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
