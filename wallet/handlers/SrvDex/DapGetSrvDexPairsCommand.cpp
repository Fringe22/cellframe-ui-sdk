#include "DapGetSrvDexPairsCommand.h"
#include "Factory/CommandRegistration.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexPairsRequest.h"
#include "Requests/Response/DapListNetworksResponse.h"
#include "DapRequestBoundary.h"

DapGetSrvDexPairsCommand::DapGetSrvDexPairsCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetSrvDexPairsCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString currentNodeUrl = nodeUrl();
    QStringList netList = paramsMap.value(Dap::KeysParam::NETWORK_LIST).toStringList();
    
    if (!net.isEmpty())
    {
        netList.append(net);
    }
    else if (netList.isEmpty())
    {
        auto cppNetworks = DapListNetworksResponse(operationContext()).getListNetworks(Dap::toParamMap(paramsMap));
        for(const auto& n : cppNetworks)
            netList.append(QString::fromStdString(n));
    }

    QJsonObject obj;

    for (const QString &network : std::as_const(netList))
    {
        QVariantMap request = {
            {Dap::KeysParam::NETWORK_NAME, network},
            {Dap::KeysParam::NODE_URL, currentNodeUrl}
        };
        
        auto resultJson = DapSrvDexPairsRequest(operationContext()).requestToNode(Dap::toParamMap(request));
        auto resultStruct = DapRequestBase::getJsonResult(resultJson.get(), "DapGetSrvDexPairsCommand get pairs");

        QJsonValue result = Dap::toQJsonValue(resultStruct.result);
        
        if(result.isArray() && !result.toArray().isEmpty())
        {
            auto firstElement = result.toArray().first();
            if(firstElement.isObject())
            {
                obj.insert(network, firstElement.toObject());
            }
        }
        else if(result.isObject())
        {
            obj.insert(network, result.toObject());
        }
        else
        {
            qWarning() << "[DapGetSrvDexPairsCommand] Invalid response format";
            continue;
        }
    }

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, obj);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetSrvDexPairsCommand, "exchange")
