#include "DapGetNetworksStateCommand.h"
#include "handlers/Requests/Response/DapListNetworksResponse.h"
#include "handlers/Requests/Response/DapNetworkStatusResponse.h"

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
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);

    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    NetworkSpace::NetworkStatus w3Result;

    QStringList listNetworks;
    QString errorMsg;
    QJsonArray netArr;

    if(isWeb3)
    {
        listNetworks.append(net);
    }
    else if(!netList.isEmpty())
    {
        listNetworks.append(netList);
    }
    else
    {
        listNetworks = DapListNetworksResponse().getListNetworks(paramsMap);
    }

    // Get state of each network
    for(const QString &net : std::as_const(listNetworks))
    {
        QJsonObject netOjb;
        QVariantMap request = {{Dap::KeysParam::NETWORK_NAME, net}
                               ,{Dap::KeysParam::NODE_URL, nodeUrl}};
        auto result = DapNetworkStatusResponse().getNetworkStatus(request, &errorMsg);

        if(!errorMsg.isEmpty())
            qWarning() << "Error. There are problems in the output." << errorMsg;

        netOjb.insert("name", result.network.isEmpty() ? net : result.network);
        netOjb.insert("networkState", result.currantState);
        netOjb.insert("targetState", result.targetState);
        netOjb.insert("nodeAddress", result.currentAddress);
        netOjb.insert("errorMessage", errorMsg);
        netOjb.insert("linksCount", result.totalLinks.isEmpty() ? "0" : result.totalLinks);
        netOjb.insert("activeLinksCount", result.activeLinks.isEmpty() ? "0" : result.activeLinks);

        netOjb.insert("displayNetworkState", convertState(result.currantState));
        netOjb.insert("displayTargetState", convertState(result.targetState));
        if(isWeb3)
        {
            netOjb.insert("syncPercent", result.syncPercent);
        }
        else
        {
            double percent = result.syncPercent.toInt();
            percent *= 0.45f;
            netOjb.insert("syncPercent", percent);
        }
        netArr.append(netOjb);

        if(isWeb3)
            w3Result = result;
    }

    QJsonObject resultObj;

    if(isWeb3)
    {
        if(!errorMsg.isEmpty())
            resultObj.insert(ERROR_KEY, errorMsg);

        QJsonObject sourceData = netArr[0].toObject();
        QJsonObject data;
        data.insert("active_links_count", w3Result.activeLinks);
        data.insert("links_count", w3Result.totalLinks);
        data.insert("node_address", w3Result.currentAddress);
        data.insert("state", w3Result.currantState);
        data.insert("target_state", w3Result.targetState);
        data.insert("sync_percent", w3Result.syncPercent);

        resultObj.insert(RESULT_KEY, data);
        addWeb3Result(resultObj, args);
    }
    else
    {
        resultObj.insert(RESULT_KEY, netArr);
    }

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
