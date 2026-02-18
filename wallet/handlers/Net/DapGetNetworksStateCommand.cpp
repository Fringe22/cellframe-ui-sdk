#include "DapGetNetworksStateCommand.h"
#include "Response/DapListNetworksResponse.h"
#include "Response/DapNetworkStatusResponse.h"
#include "Factory/CommandRegistration.h"
#include "DapRequestBoundary.h"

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
    std::string errorMsg;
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
        auto networks = DapListNetworksResponse().getListNetworks(Dap::toParamMap(paramsMap));
        for(const auto& n : networks)
            listNetworks.append(QString::fromStdString(n));
    }

    // Get state of each network
    for(const QString &netName : std::as_const(listNetworks))
    {
        QJsonObject netObj;
        Dap::ParamMap request = {{Dap::KeysParam::NETWORK_NAME, netName.toStdString()}
                                ,{Dap::KeysParam::NODE_URL, currentNodeUrl.toStdString()}};
        auto result = DapNetworkStatusResponse().getNetworkStatus(request, &errorMsg);

        if(!errorMsg.empty())
            qWarning() << "Error. There are problems in the output." << QString::fromStdString(errorMsg);

        QString qNetwork = QString::fromStdString(result.network);
        QString qCurrantState = QString::fromStdString(result.currantState);
        QString qTargetState = QString::fromStdString(result.targetState);
        QString qCurrentAddress = QString::fromStdString(result.currentAddress);
        QString qTotalLinks = QString::fromStdString(result.totalLinks);
        QString qActiveLinks = QString::fromStdString(result.activeLinks);
        QString qSyncPercent = QString::fromStdString(result.syncPercent);

        netObj.insert("name", qNetwork.isEmpty() ? netName : qNetwork);
        netObj.insert("networkState", qCurrantState);
        netObj.insert("targetState", qTargetState);
        netObj.insert("nodeAddress", qCurrentAddress);
        netObj.insert("errorMessage", QString::fromStdString(errorMsg));
        netObj.insert("linksCount", qTotalLinks.isEmpty() ? "0" : qTotalLinks);
        netObj.insert("activeLinksCount", qActiveLinks.isEmpty() ? "0" : qActiveLinks);

        netObj.insert("displayNetworkState", convertState(qCurrantState));
        netObj.insert("displayTargetState", convertState(qTargetState));

        // UI format: syncPercent with 0.45 modifier
        double percent = qSyncPercent.toInt();
        percent *= 0.45f;
        netObj.insert("syncPercent", percent);

        // Raw value for Web3 postprocessing
        netObj.insert("syncPercentRaw", qSyncPercent);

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
