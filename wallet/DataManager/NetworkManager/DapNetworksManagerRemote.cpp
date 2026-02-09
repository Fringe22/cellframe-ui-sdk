#include "DapNetworksManagerRemote.h"
#include "DapServiceControllerBase.h"
#include "CommandKeys.h"
#include "DapDataManager.h"
#include <QJsonArray>
#include "Dispatcher/AppCommandDispatcher.h"
#include "Core/SessionRegistry.h"

DapNetworksManagerRemote::DapNetworksManagerRemote(DapDataManager *dataManager)
    : DapNetworksManagerBase(dataManager)
    , m_netListTimer(new QTimer(this))
    , m_requestTimeoutTimer(new QTimer(this))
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

DapNetworksManagerRemote::~DapNetworksManagerRemote()
{
    if (m_netListTimer) {
        m_netListTimer->stop();
    }
    if (m_requestTimeoutTimer) {
        m_requestTimeoutTimer->stop();
    }
}

void DapNetworksManagerRemote::requestNetworkList()
{
    if(!isSendRequest)
    {
        isSendRequest = true;
        
        QVariantMap listRequest = {};
        QPointer<DapNetworksManagerRemote> self = this;
        CommandExecution::AppCommandDispatcher::instance()->dispatch(
            CommandExecution::CommandRequest::forSystem("DapGetListNetworksCommand", listRequest,
                [self](const QVariant& result) { if (self) self->networkListRespond(result); }));
    }
}

void DapNetworksManagerRemote::onRequestTimeout()
{
    qWarning() << "[DapNetworksManagerRemote] Request timeout - no response received";
    isSendRequest = false;  // Reset flag to allow new requests
    
    m_retryCount++;
    if (m_retryCount < MAX_RETRY_COUNT) {
        qDebug() << "[DapNetworksManagerRemote] Retry" << m_retryCount << "of" << MAX_RETRY_COUNT;
        m_netListTimer->start(RETRY_INTERVAL_MS);  // Quick retry
    } else {
        qWarning() << "[DapNetworksManagerRemote] Max retries reached, will try again in 10 seconds";
        m_retryCount = 0;
        m_netListTimer->start(10000);  // Normal interval after max retries
    }
}

void DapNetworksManagerRemote::requestNetworskInfo()
{
    QVariantMap request = {{Dap::KeysParam::NETWORK_LIST, getNetworkList()}};

    QPointer<DapNetworksManagerRemote> self = this;
    CommandExecution::AppCommandDispatcher::instance()->dispatch(
        CommandExecution::CommandRequest::forSystem("DapGetNetworksStateCommand", request,
            [self](const QVariant& result) { if (self) self->networksStatesRespond(result); }));
}

void DapNetworksManagerRemote::networkListRespond(const QVariant &rcvData)
{
    m_requestTimeoutTimer->stop();  // Stop timeout timer - we got a response
    isSendRequest = false;

    QJsonDocument replyDoc = QJsonDocument::fromJson(rcvData.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonArray resultArr = replyObj[Dap::CommandParamKeys::RESULT_KEY].toArray();
    
    // Check for error response
    if (replyObj.contains("error") || rcvData.toByteArray().isEmpty()) {
        qWarning() << "[DapNetworksManagerRemote] Error or empty response received";
        m_retryCount++;
        if (m_retryCount < MAX_RETRY_COUNT) {
            qDebug() << "[DapNetworksManagerRemote] Retry" << m_retryCount << "of" << MAX_RETRY_COUNT;
            m_netListTimer->start(RETRY_INTERVAL_MS);
        } else {
            m_retryCount = 0;
            m_netListTimer->start(10000);
        }
        return;
    }
    
    if(resultArr.isEmpty())
    {
        qDebug() << "[DapNetworksManagerRemote] Empty network list received";
        if(!getNetworkList().isEmpty())
        {
            netListClear();
        }
        else
        {
            // No networks yet - retry quickly
            m_netListTimer->start(RETRY_INTERVAL_MS);
        }
        return;
    }
    
    // Success! Reset retry count
    m_retryCount = 0;
    qDebug() << "[DapNetworksManagerRemote] Network list received:" << resultArr.size() << "networks";
    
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
    m_netListTimer->start(30000);  // Normal interval on success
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
    qDebug() << "[DapNetworksManagerRemote] Clearing and updating data";
    m_newtworksInfo.clear();
    m_netListTimer->stop();
    m_requestTimeoutTimer->stop();
    netListClear();
    m_netsLoadProgress.clear();
    isSendRequest = false;
    m_retryCount = 0;
    requestNetworkList();
    m_netListTimer->start(10000);
}


void DapNetworksManagerRemote::netListClearAndUpdate()
{
    clearAndUpdateDataSlot();
}
