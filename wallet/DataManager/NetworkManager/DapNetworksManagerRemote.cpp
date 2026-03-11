#include "DapNetworksManagerRemote.h"
#include "DapServiceControllerBase.h"
#include "CommandKeys.h"
#include "DapDataManager.h"
#include <QJsonArray>
#include "Dispatcher/AppCommandRunner.h"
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
        AppCommandRunner::runSystem("DapGetListNetworksCommand", listRequest, this, &DapNetworksManagerRemote::networkListRespond);
    }
}

void DapNetworksManagerRemote::onRequestTimeout()
{
    qWarning() << "[DapNetworksManagerRemote] Request timeout - no response received";
    isSendRequest = false;  // Reset flag to allow new requests

    m_retryCount++;
    if (m_retryCount < MAX_RETRY_COUNT)
    {
        qDebug() << "[DapNetworksManagerRemote] Retry" << m_retryCount << "of" << MAX_RETRY_COUNT;
        m_netListTimer->start(RETRY_INTERVAL_MS);  // Quick retry
    }
    else
    {
        qWarning() << "[DapNetworksManagerRemote] Max retries reached — node unreachable";
        setRemoteConnected(false);
        m_retryCount = 0;
        m_netListTimer->start(10000);  // Normal interval after max retries
    }
}

void DapNetworksManagerRemote::requestNetworskInfo()
{
    QVariantMap request = {{Dap::KeysParam::NETWORK_LIST, getNetworkList()}};

    AppCommandRunner::runSystem("DapGetNetworksStateCommand", request, this, &DapNetworksManagerRemote::networksStatesRespond);
}

void DapNetworksManagerRemote::networkListRespond(const QVariant &rcvData)
{
    m_requestTimeoutTimer->stop();  // Stop timeout timer - we got a response
    isSendRequest = false;

    QJsonDocument replyDoc = QJsonDocument::fromJson(rcvData.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonArray resultArr = replyObj[Dap::CommandParamKeys::RESULT_KEY].toArray();
    
    // Check for error response
    if (replyObj.contains("error") || rcvData.toByteArray().isEmpty())
    {
        qWarning() << "[DapNetworksManagerRemote] Error or empty response received";
        m_retryCount++;
        if (m_retryCount < MAX_RETRY_COUNT)
        {
            qDebug() << "[DapNetworksManagerRemote] Retry" << m_retryCount << "of" << MAX_RETRY_COUNT;
            m_netListTimer->start(RETRY_INTERVAL_MS);
        }
        else
        {
            qWarning() << "[DapNetworksManagerRemote] Max retries reached — node unreachable";
            setRemoteConnected(false);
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
    
    // Success! Reset retry count and mark as connected
    m_retryCount = 0;
    setRemoteConnected(true);
    qDebug() << "[DapNetworksManagerRemote] Network list received:" << resultArr.size() << "networks";
    
    QStringList netList;
    for(const auto& itemValue: std::as_const(resultArr))
    {
        QString network = itemValue.toString();
        netList.append(network);
    }
    // Force update if flag is set (e.g. after reconnection), or if list actually changed
    bool shouldUpdate = m_forceNextUpdate || !DapCommonMethods::isEqualStringList(getNetworkList(), netList);
    m_forceNextUpdate = false;  // Reset flag
    if(shouldUpdate)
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
    m_isConnected = false;
    requestNetworkList();
    m_netListTimer->start(10000);
}


void DapNetworksManagerRemote::netListClearAndUpdate()
{
    clearAndUpdateDataSlot();
}

void DapNetworksManagerRemote::setRemoteConnected(bool connected)
{
    if (m_isConnected == connected)
    {
        return;
    }

    m_isConnected = connected;
    qInfo() << "[DapNetworksManagerRemote] Connection state changed:"
            << (connected ? "CONNECTED" : "DISCONNECTED");

    // When connection is lost, set flag to force update on reconnect.
    // We don't call netListClear() here because it triggers wallet list refresh
    // which can inadvertently reset the current wallet selection.
    if (!connected)
    {
        m_forceNextUpdate = true;
    }

    emit isConnectedChanged(connected);
}
