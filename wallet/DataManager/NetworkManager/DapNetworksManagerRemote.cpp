#include "DapNetworksManagerRemote.h"
#include "DapServiceControllerBase.h"
#include "CommandKeys.h"
#include "DapDataManager.h"
#include <QJsonArray>
#include "Factory/DapTaskRunner.h"
#include "Factory/OperationContextBuilder.h"

DapNetworksManagerRemote::DapNetworksManagerRemote(DapDataManager *dataManager)
    : DapNetworksManagerBase(dataManager)
    , m_netListTimer(new QTimer())
{
    // Timer connection setup only - no commands here!
    connect(m_netListTimer, &QTimer::timeout, this, &DapNetworksManagerRemote::requestNetworkList);
    // NOTE: requestNetworkList() and timer start moved to startPolling()
}

void DapNetworksManagerRemote::startPolling()
{
    qInfo() << "[DapNetworksManagerRemote] Starting network polling";
    requestNetworkList();
    m_netListTimer->start(10000);
}

void DapNetworksManagerRemote::requestNetworkList()
{
    if(!isSendRequest)
    {
        isSendRequest = true;
        const auto& config = nodeConfig();
        
        // Only params needed by command logic - routing info in context
        QVariantMap listRequest = {};
        auto [ctx, session] = CommandExecution::OperationContextBuilder::create("DapGetListNetworksCommand")
            .withSystemSession()
            .withParams(listRequest)
            .withNodeUrl(config.nodeUrl)
            .withNodeMode(config.nodeMode)
            .build();
        QPointer<DapNetworksManagerRemote> self = this;
        DapTaskRunner::runWithContext("DapGetListNetworksCommand", listRequest, ctx, session,
            [self](const QVariant& result) { if (self) self->networkListRespond(result); });
    }
}

void DapNetworksManagerRemote::requestNetworskInfo()
{
    const auto& config = nodeConfig();
    
    // Only command-specific params - routing info in context
    QVariantMap request = {{Dap::KeysParam::NETWORK_LIST, getNetworkList()}};

    auto [stateCtx, stateSession] = CommandExecution::OperationContextBuilder::create("DapGetNetworksStateCommand")
        .withSystemSession()
        .withParams(request)
        .withNodeUrl(config.nodeUrl)
        .withNodeMode(config.nodeMode)
        .build();
    QPointer<DapNetworksManagerRemote> self = this;
    DapTaskRunner::runWithContext("DapGetNetworksStateCommand", request, stateCtx, stateSession,
        [self](const QVariant& result) { if (self) self->networksStatesRespond(result); });
}

void DapNetworksManagerRemote::networkListRespond(const QVariant &rcvData)
{
    isSendRequest = false;

    QJsonDocument replyDoc = QJsonDocument::fromJson(rcvData.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonArray resultArr = replyObj[Dap::CommandParamKeys::RESULT_KEY].toArray();
    // m_netListTimer->stop();
    if(resultArr.isEmpty())
    {
        if(!getNetworkList().isEmpty())
        {
            netListClear();
        }
        else
        {
            m_netListTimer->start(1000);
        }
        return;
    }
    QStringList netList;
    for(const auto& itemValue: std::as_const(resultArr))
    {
        QString network = itemValue.toString();
        netList.append(network);
    }
    if(!DapCommonMethods::isEqualStringList(getNetworkList(), netList))
    {
        QStringList toRemoveList = DapCommonMethods::getDifference(getNetworkList(), netList);
        if(!toRemoveList.isEmpty())
        {
            emit deleteNetworksSignal(toRemoveList);
        }
        setNetList(netList);

        for(const QString& network: std::as_const(netList))
        {
            NetworkInfo networkItem;
            networkItem.networkName  = network;
            emit updateNetworkInfoSignal(networkItem);
        }
    }
    m_netListTimer->start(30000);
    requestNetworskInfo();
}

void DapNetworksManagerRemote::networksStatesRespond(const QVariant &rcvData)
{
    QJsonObject obj = QJsonDocument::fromJson(rcvData.toByteArray()).object();
    QJsonArray arr = obj[Dap::CommandParamKeys::RESULT_KEY].toArray();

    for(auto item : std::as_const(arr))
    {
        NetworkInfo netInfo;
        QJsonObject netObj = item.toObject();

        netInfo.networkName;

        netInfo.networkName         = netObj["name"].toString();
        netInfo.networkState        = netObj["networkState"].toString();
        netInfo.targetState         = netObj["targetState"].toString();
        netInfo.address             = netObj["nodeAddress"].toString();
        netInfo.activeLinksCount    = netObj["activeLinksCount"].toString();
        netInfo.linksCount          = netObj["linksCount"].toString();
        netInfo.syncPercent         = netObj["syncPercent"].toString();
        netInfo.errorMessage        = netObj["errorMessage"].toString();
        netInfo.displayNetworkState = netObj["displayNetworkState"].toString();
        netInfo.displayTargetState  = netObj["displayTargetState"].toString();

        emit updateNetworkInfoSignal(netInfo);
        updateNetsInfo(netInfo);
    }
}

void DapNetworksManagerRemote::clearAndUpdateDataSlot()
{
    m_newtworksInfo.clear();
    m_netListTimer->stop();
    netListClear();
    m_netsLoadProgress.clear();
    isSendRequest = false;
    requestNetworkList();
    m_netListTimer->start(10000);
}


void DapNetworksManagerRemote::netListClearAndUpdate()
{
    clearAndUpdateDataSlot();
}
