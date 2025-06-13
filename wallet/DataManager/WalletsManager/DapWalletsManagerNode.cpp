#include "DapWalletsManagerNode.h"
#include "DapServiceControllerBase.h"
#include "DapDataManager.h"
#include <QMap>
#include "DapTransactionQueueController.h"
#include "Factory/DapTaskRunner.h"

DapWalletsManagerNode::DapWalletsManagerNode(DapDataManager *dataManager)
    : DapWalletsManagerBase(dataManager)
    , m_walletsListTimer(new QTimer())
    , m_timerUpdateWallet(new QTimer())
    , m_timerFeeUpdateWallet(new QTimer())
{
    connect(m_walletsListTimer, &QTimer::timeout, this, &DapWalletsManagerNode::updateListWallets, Qt::QueuedConnection);
    connect(m_timerUpdateWallet, &QTimer::timeout, this, &DapWalletsManagerNode::updateCurrentWallet);
}

void DapWalletsManagerNode::initManager()
{
    updateListWallets();
    m_walletsListTimer->start(TIME_WALLET_LIST_UPDATE);
}

void DapWalletsManagerNode::netListChangedSlot()
{
    DapWalletsManagerBase::netListChangedSlot();
    updateInfoWallets();
}

void DapWalletsManagerNode::updateCurrentWallet()
{
    if(!m_priorityWallet.isEmpty())
    {
        m_lastRequestInfoNetworkName.clear();
        m_isRequestInfo = false;
        m_requestInfoWalletsName.clear();
        m_requestInfoWalletsName.append(m_walletsForUpdate);
        m_requestInfoWalletsName.append(m_priorityWallet);

        auto netList = m_dataManager->getNetworkList();
        if(netList.isEmpty())
        {
            return;
        }
        m_lastRequestInfoNetworkName.append(netList.first());

        requestWalletInfo(m_requestInfoWalletsName.last(), m_lastRequestInfoNetworkName.last());
    }
}

void DapWalletsManagerNode::fullUpdate()
{
    if(!m_walletsForUpdate.isEmpty())
    {
        updateInfoWallets();
    }
}

void DapWalletsManagerNode::startBackgroundUpdate(const QStringList& walletsList)
{
    DapWalletsManagerBase::startBackgroundUpdate(walletsList);
    if(m_fullUpdate)
    {
        m_fullUpdate->stop();
        delete m_fullUpdate;
    }
    m_fullUpdate = new QTimer();
    connect(m_fullUpdate, &QTimer::timeout, this, &DapWalletsManagerNode::fullUpdate);

    m_fullUpdate->start(FULL_TIMEOUT_UPDATE);
    fullUpdate();
}

void DapWalletsManagerNode::walletsListReceived(const QVariant &rcvData)
{
    auto byteArrayData = DapCommonMethods::convertJsonResult(rcvData.toByteArray());
    if(m_walletListCash == byteArrayData)
    {
        return;
    }
    m_walletListCash = byteArrayData;

    if(!m_isFirstRespond) m_isFirstRespond = true;

    QJsonDocument document = QJsonDocument::fromJson(byteArrayData);
    if(document.isNull() || document.isEmpty())
    {
        return;
    }

    QJsonArray walletArray = document.array();
    QStringList newListWallet;

    bool isUpdateWallet = false;

    for(const QJsonValue &value: walletArray)
    {
        QJsonObject tmpObject = value.toObject();
        if(tmpObject.contains(Dap::JsonKeys::NAME) && tmpObject.contains(Dap::JsonKeys::STATUS))
        {
            QString walletName = tmpObject[Dap::JsonKeys::NAME].toString();
            newListWallet.append(walletName);
            if(walletName.isEmpty())
            {
                continue;
            }

            if(m_walletsInfo.contains(walletName))
            {
                if(m_walletsInfo[walletName].status != tmpObject[Dap::JsonKeys::STATUS].toString())
                {
                    m_walletsInfo[walletName].status = tmpObject[Dap::JsonKeys::STATUS].toString();
                    emit walletInfoChanged(m_walletsInfo.value(walletName));
                    // sendWalletListChanged();
                    isUpdateWallet = true;
                }
            }
            else
            {
                CommonWallet::WalletInfo tmpWallet;
                tmpWallet.walletName = walletName;
                tmpWallet.isNodeWallet = true;
                tmpWallet.status = tmpObject[Dap::JsonKeys::STATUS].toString();
                m_walletsInfo.insert(walletName, std::move(tmpWallet));
                isUpdateWallet = true;
            }
        }
    }

    QStringList curListWallet = m_walletsInfo.keys();
    if(!DapCommonMethods::isEqualStringList(newListWallet, curListWallet))
    {
        QStringList toRemoveList = DapCommonMethods::getDifference(curListWallet, newListWallet);
        for(const auto& wallet: toRemoveList)
        {
            m_walletsInfo.remove(wallet);
            isUpdateWallet = true;
        }
    }

    sendIsFirstUpdate();
    if(isUpdateWallet || updateWalletModel())
    {
        m_lastRequestInfoNetworkName.clear();
        updateInfoWallets();
        sendWalletListChanged();
    }
}

bool DapWalletsManagerNode::updateWalletModel()
{
    auto netList = m_dataManager->getNetworkList();
    bool isUpdate = false;
    for(auto& wallet: m_walletsInfo)
    {
        auto currentNets = wallet.walletInfo.keys();
        if(DapCommonMethods::isEqualStringList(currentNets, netList))
        {
            continue;
        }
        QStringList toAppendList = DapCommonMethods::getDifference(netList, currentNets);
        QStringList toRemoveList = DapCommonMethods::getDifference(currentNets, netList);
        for(const auto& network: toAppendList)
        {
            CommonWallet::WalletNetworkInfo info;
            info.network = network;
            wallet.walletInfo.insert(network, std::move(info));
            isUpdate = true;
        }
        for(const auto& network: toRemoveList)
        {
            wallet.walletInfo.remove(network);
            isUpdate = true;
        }
    }
    return isUpdate;
}

void DapWalletsManagerNode::rcvWalletInfo(const QVariant &rcvData)
{
    if(m_priorityWallet.isEmpty() || m_lastRequestInfoNetworkName.isEmpty())
    {
        m_isRequestInfo = false;

        if(!m_lastRequestInfoNetworkName.isEmpty()) m_lastRequestInfoNetworkName.clear();
        return;
    }

    auto byteArrayData = DapCommonMethods::convertJsonResult(rcvData.toByteArray());
    QJsonDocument document = QJsonDocument::fromJson(byteArrayData);

    if(document.isNull() || document.isEmpty())
    {
        m_isRequestInfo = false;
        return;
    }

    QJsonObject inObject = document.object();

    QString walletName = inObject.value(Dap::JsonKeys::WALLET_NAME).toString();
    QString networkName = inObject.value(Dap::JsonKeys::NETWORK_NAME).toString();

    m_isRequestInfo = false;

    QJsonObject netObject = inObject.value(Dap::JsonKeys::NETWORK).toObject();
    QString netWalletAddress = netObject.value(Dap::JsonKeys::ADDRESS).toString();

    QJsonArray tokens = netObject.value(Dap::JsonKeys::TOKENS).toArray();
    CommonWallet::WalletNetworkInfo netInfo;
    netInfo.network = networkName;
    netInfo.address = netWalletAddress;
    for(const auto& value: tokens)
    {
        auto object = value.toObject();
        CommonWallet::WalletTokensInfo token;
        token.tokenName = object.value(Dap::JsonKeys::TOKEN_NAME).toString();
        token.value = object.value(Dap::JsonKeys::BALANCE).toString();
        token.availableCoins = object.value(Dap::JsonKeys::AVAILABLE_COINS).toString();
        token.availableDatoshi = object.value(Dap::JsonKeys::AVAILABLE_DATOSHI).toString();
        token.datoshi = object.value(Dap::JsonKeys::DATOSHI).toString();
        token.ticker = object.value(Dap::JsonKeys::TOKEN_NAME).toString();
        token.network = networkName;
        token.isLoad = true;
        netInfo.networkInfo.append(std::move(token));
    }
    netInfo.isLoad = true;

    if(!m_walletsInfo.contains(walletName))
    {
        qWarning() << "[DapWalletsManagerNode] The list does not contain a wallet with the name " << walletName;
        return;
    }

    auto& wallet = m_walletsInfo[walletName];
    if(!wallet.walletInfo.contains(networkName))
    {
        wallet.isLoad = true;
        wallet.walletInfo.insert(networkName, netInfo);
        emit walletInfoChanged(m_walletsInfo.value(walletName), networkName);
        // sendWalletListChanged();
    }
    else
    {
        bool isUpdateNetwork = false;
        auto& network = wallet.walletInfo[networkName];
        auto getListToken = [](const QList<CommonWallet::WalletTokensInfo>& list) -> QStringList
        {
            QStringList result;
            for(auto& item: list)
            {
                result.append(item.tokenName);
            }
            return result;
        };
        QStringList newItem = getListToken(netInfo.networkInfo);
        QStringList currItem = getListToken(network.networkInfo);

        QStringList toAppToken = DapCommonMethods::getDifference(newItem, currItem);

        for(auto& newItem: netInfo.networkInfo)
        {
            if(toAppToken.contains(newItem.tokenName))
            {
                network.networkInfo.append(newItem);
                isUpdateNetwork = true;
                continue;
            }
            for(auto& item: network.networkInfo)
            {
                if(newItem.tokenName != item.tokenName)
                {
                    continue;
                }
                if(item.datoshi != newItem.datoshi ||
                    item.availableDatoshi != newItem.availableDatoshi)
                {
                    item = newItem;
                    isUpdateNetwork = true;
                }
            }
        }

        if(netInfo.isLoad != network.isLoad)
        {
            wallet.walletInfo[networkName].isLoad = netInfo.isLoad;
            isUpdateNetwork = true;
        }

        if(wallet.walletInfo[networkName].address.isEmpty())
        {
            wallet.isLoad = true;
            wallet.walletInfo.insert(networkName, netInfo);
            isUpdateNetwork = true;
        }

        if(isUpdateNetwork)
        {        
            emit walletInfoChanged(m_walletsInfo.value(walletName), networkName);
        }
    }
    updateInfoWallets();
}

void DapWalletsManagerNode::updateInfoWallets(const QString &walletName)
{
    if(!walletName.isEmpty() && walletName != m_priorityWallet)
    {
        m_priorityWallet = walletName;

        updateCurrentWallet();
        return;
    }

    if(m_isRequestInfo)
    {
        return;
    }

    if(m_priorityWallet.isEmpty() && m_walletsForUpdate.isEmpty())
    {
        return;
    }

    m_timerUpdateWallet->stop();
    auto netList = m_dataManager->getNetworkList();
    if(netList.isEmpty() || m_walletsInfo.isEmpty())
    {
        m_timerUpdateWallet->start(1000);
        m_lastRequestInfoNetworkName.clear();

        return;
    }
    // auto walletList = m_walletsInfo.keys();
    auto walletList = getActiveWalletList();

    if(m_requestInfoWalletsName.isEmpty() || m_lastRequestInfoNetworkName.isEmpty())
    {
        for(const auto& wallet: std::as_const(m_walletsForUpdate))
        {
            if(!walletList.contains(wallet))
            {
                m_requestInfoWalletsName.append(wallet);
                continue;
            }
            if(!m_requestInfoWalletsName.contains(wallet))
            {
                m_requestInfoWalletsName.append(wallet);
                break;
            }
        }
        if(m_requestInfoWalletsName.size() <= m_walletsForUpdate.size() && !walletList.contains(m_requestInfoWalletsName.last()))
        {
            m_requestInfoWalletsName.clear();
            m_lastRequestInfoNetworkName.clear();
            m_timerUpdateWallet->start(TIME_WALLET_INFO_UPDATE);
            return;
        }
        m_lastRequestInfoNetworkName.append(netList[0]);
    }
    else if(!netList.contains(m_lastRequestInfoNetworkName.last()))
    {
        m_lastRequestInfoNetworkName.clear();
        m_lastRequestInfoNetworkName.append(netList[0]);
    }
    else
    {
        QString network;
        for(const auto& net: std::as_const(netList))
        {
            if(!m_lastRequestInfoNetworkName.contains(net))
            {
                network = net;
            }
        }

        if(!network.isEmpty())
        {
            m_lastRequestInfoNetworkName.append(network);
        }
        else
        {
            m_lastRequestInfoNetworkName.clear();
            m_lastRequestInfoNetworkName.append(netList[0]);
            if(m_requestInfoWalletsName.size() < m_walletsForUpdate.size())
            {
                for(const auto& wallet: std::as_const(m_walletsForUpdate))
                {
                    if(!walletList.contains(wallet))
                    {
                        m_requestInfoWalletsName.append(wallet);
                        continue;
                    }
                    if(!m_requestInfoWalletsName.contains(wallet))
                    {
                        m_requestInfoWalletsName.append(wallet);
                        break;
                    }
                }
                if(m_requestInfoWalletsName.size() <= m_walletsForUpdate.size() && !walletList.contains(m_requestInfoWalletsName.last()))
                {
                    m_requestInfoWalletsName.clear();
                    m_lastRequestInfoNetworkName.clear();
                    m_timerUpdateWallet->start(TIME_WALLET_INFO_UPDATE);
                    return;
                }
            }
            else
            {
                m_requestInfoWalletsName.clear();
                m_lastRequestInfoNetworkName.clear();
                m_timerUpdateWallet->start(TIME_WALLET_INFO_UPDATE);
                return;
            }
        }
    }

    requestWalletInfo(m_requestInfoWalletsName.last(), m_lastRequestInfoNetworkName.last());
}

void DapWalletsManagerNode::cleareData()
{
    m_walletsInfo.clear();
    m_walletListCash.clear();
    m_lastRequestInfoNetworkName.clear();
    m_isRequestInfo = false;
    m_isFirstRespond = false;
}

void DapWalletsManagerNode::updateData()
{
    initManager();
}

void DapWalletsManagerNode::updateListWallets()
{
    QVariantMap request = {{Dap::KeysParam::NODE_MODE_KEY, Dap::NodeMode::LOCAL_MODE}
                           ,{Dap::KeysParam::NODE_URL, m_dataManager->getUrlNode()}};

    DapTaskRunner::run("DapGetListWalletsNodeCommand", request, this, &DapWalletsManagerNode::walletsListReceived);
}

void DapWalletsManagerNode::requestWalletInfo(const QString& walletName, const QString& network)
{
    m_isRequestInfo = true;
    QString nodeMade = Dap::NodeMode::LOCAL_MODE;
    QVariantMap request = {{Dap::KeysParam::NODE_MODE_KEY, nodeMade}
                           ,{Dap::KeysParam::NETWORK_NAME, network}
                           ,{Dap::KeysParam::WALLET_NAME, walletName}
                           ,{Dap::KeysParam::NODE_URL, m_dataManager->getUrlNode()}};
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    DapTaskRunner::run("DapGetWalletInfoCommand", request, this, &DapWalletsManagerNode::rcvWalletInfo, controller ? controller : nullptr);
}
