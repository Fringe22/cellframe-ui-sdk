#include "DapGetNetworksStateCommand.h"
#include "Response/DapListNetworksResponse.h"
#include "Response/DapNetworkStatusResponse.h"
#include "Factory/CommandRegistration.h"

const QMap<QString, QString> DapGetNetworksStateCommand::s_stateStrings = {
    { "NET_STATE_OFFLINE", "OFFLINE"},
    { "NET_STATE_ONLINE", "ONLINE"},
    { "NET_STATE_LINKS_PREPARE", "LINKS PREPARE"},
    { "NET_STATE_LINKS_ESTABLISHED", "LINKS ESTABLISHED"},
    { "NET_STATE_LINKS_CONNECTING", "LINKS CONNECTING"},
    { "NET_STATE_SYNC_CHAINS", "SYNC CHAINS"},
    { "NET_STATE_SYNC_GDB", "SYNC GDB"},
    { "NET_STATE_ADDR_REQUEST", "ADDR REQUEST"},
    { "UNDEFINED", "ERROR"}
};

DapGetNetworksStateCommand::DapGetNetworksStateCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetNetworksStateCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QStringList netList = paramsMap.value(Dap::KeysParam::NETWORK_LIST).toStringList();

    // Get nodeUrl from operation context
    QString currentNodeUrl = nodeUrl();

    QStringList listNetworks;
    QString errorMsg;
    QJsonArray netArr;

    // Determine which networks to query
    if(!net.isEmpty())
    {
        listNetworks.append(net);
    }
    else if(!netList.isEmpty())
    {
        listNetworks.append(netList);
    }
    else
    {
        // Pass nodeUrl for network list request
        paramsMap[Dap::KeysParam::NODE_URL] = currentNodeUrl;
        listNetworks = DapListNetworksResponse().getListNetworks(paramsMap);
    }

    // Get state of each network
    for(const QString &netName : std::as_const(listNetworks))
    {
        QJsonObject netObj;
        QVariantMap request = {{Dap::KeysParam::NETWORK_NAME, netName}
                               ,{Dap::KeysParam::NODE_URL, currentNodeUrl}};
        auto result = DapNetworkStatusResponse().getNetworkStatus(request, &errorMsg);

        if(!errorMsg.isEmpty())
            qWarning() << "Error. There are problems in the output." << errorMsg;

        netObj.insert("name", result.network.isEmpty() ? netName : result.network);
        netObj.insert("networkState", result.currantState);
        netObj.insert("targetState", result.targetState);
        netObj.insert("nodeAddress", result.currentAddress);
        netObj.insert("errorMessage", errorMsg);
        netObj.insert("linksCount", result.totalLinks.isEmpty() ? "0" : result.totalLinks);
        netObj.insert("activeLinksCount", result.activeLinks.isEmpty() ? "0" : result.activeLinks);

        netObj.insert("displayNetworkState", convertState(result.currantState));
        netObj.insert("displayTargetState", convertState(result.targetState));
        
        // UI format: syncPercent with 0.45 modifier
        double percent = result.syncPercent.toInt();
        percent *= 0.45f;
        netObj.insert("syncPercent", percent);
        
        // Raw value for Web3 postprocessing
        netObj.insert("syncPercentRaw", result.syncPercent);
        
        netArr.append(netObj);
    }

    QJsonObject resultObj;
    resultObj.insert(RESULT_KEY, netArr);

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

QString DapGetNetworksStateCommand::convertState(const QString &state)
{
    if(s_stateStrings.contains(state))
    {
        return s_stateStrings[state];
    }

    auto substr = QString("NET_STATE_");
    if(state.contains(substr))
    {
        QString result = state;
        result.remove(substr);
        return result;
    }

    return state;
}

REGISTER_COMMAND_READ(DapGetNetworksStateCommand, "network")
