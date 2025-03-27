#include "DapNetIdCommand.h"


DapNetIdCommand::DapNetIdCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapNetIdCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap params = args.toMap();
    QString net = params.value(Dap::KeysParam::NETWORK_NAME).toString();

    auto result = cmdList->getNetworkIdCommand(net).toString();

    auto list = result.split('\n');
    auto getValue = [](const QString& str) ->QString
    {
        auto value = str.trimmed().split(": ");
        if(value.size() != 2)
        {
            qWarning() << "The data output format has changed";
            return QString();
        }
        return value[1].trimmed();
    };
    QString network, id;
    for(const auto& str: list)
    {
        if(str.contains("network"))
        {
            network = getValue(str);
        }
        else if(str.contains("id"))
        {
            id = getValue(str);
        }
    }

    QJsonDocument resultDoc;
    QJsonObject resultObj;

    if(network.isEmpty() || id.isEmpty())
    {
        resultObj.insert(ERROR_KEY, result);
    }
    else
    {
        QJsonObject data;
        data.insert("network", network);
        data.insert("id", id);
        resultObj.insert(RESULT_KEY, data);
    }
    addWeb3Result(resultObj, args);
    resultDoc.setObject(resultObj);
    return resultDoc.toJson();
}
