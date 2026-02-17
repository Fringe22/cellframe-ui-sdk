#include "DapGetSrvDexPairsCommand.h"
#include "Factory/CommandRegistration.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexPairsRequest.h"
#include "Requests/Response/DapListNetworksResponse.h"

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
        netList = DapListNetworksResponse(operationContext()).getListNetworks(paramsMap);
    }

    QJsonObject obj;

    for (const QString &network : std::as_const(netList))
    {
        QVariantMap request = {
            {Dap::KeysParam::NETWORK_NAME, network},
            {Dap::KeysParam::NODE_URL, currentNodeUrl}
        };
        
        auto resultJson = DapSrvDexPairsRequest(operationContext()).requestToNode(request);
        auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapGetSrvDexPairsCommand get pairs");

        auto result = resultStruct.result;
        
        // Result can be array or object
        if (result.isArray() && !result.toArray().isEmpty())
        {
            // Take first element from array
            auto firstElement = result.toArray().first();
            if (firstElement.isObject())
            {
                obj.insert(network, firstElement.toObject());
            }
        }
        else if (result.isObject())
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
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetSrvDexPairsCommand, "exchange")
