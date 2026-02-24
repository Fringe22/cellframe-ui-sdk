#include "DapWalletsManagerBase.h"
#include "DapDataManager.h"
#include "DapTransactionQueueController.h"
#include "DapWalletInterface.h"
#include <QDateTime>

DapWalletsManagerBase::DapWalletsManagerBase(DapDataManager *dataManager)
    : DapAbstractDataManager(dataManager), m_timerUpdateWallet(new QTimer())
{
    DapTransactionQueueController *controller = DapTransactionQueueController::getTransactionController();
    if(controller)
    {
        connect(controller, &DapTransactionQueueController::queueUpdated, this, [this]
                { updateInfoWallets(m_priorityWallet); });
    }
}

void DapWalletsManagerBase::sendWalletListChanged()
{
    emit listWalletChanged();
}

void DapWalletsManagerBase::sendIsFirstUpdate()
{
    if(!m_isFirstRespond)
    {
        m_isFirstRespond = true;
        emit firstWalletListRespond();
    }
}

const QStringList DapWalletsManagerBase::getActiveWalletList() const
{
    QStringList walletList = m_authtorizedList;

    auto iterator = walletList.begin();
    while(iterator != walletList.end())
    {
        if(m_walletsInfo.value(*iterator).status == Dap::WalletStatus::NON_ACTIVE_KEY)
        {
            iterator = walletList.erase(iterator);
        }
        else
        {
            ++iterator;
        }
    }
    return walletList;
}

void DapWalletsManagerBase::walletsUpdated()
{
    clearRequestData();

    if(m_updateType == UpdateType::SINGLE_INFO_UPDATE || m_updateType == UpdateType::All)
    {
        m_updatePending = false;
        m_updateType = UpdateType::SINGLE;
        emit allWalletsInfoUpdated();
    }

    m_timerUpdateWallet->start(TIME_WALLET_INFO_UPDATE);
    m_updateType = UpdateType::SINGLE;
}

void DapWalletsManagerBase::updateAllWalletsInfo()
{
    if(m_walletsInfo.isEmpty())
    {
        return;
    }

    clearRequestData();
    m_updateType = UpdateType::SINGLE_INFO_UPDATE;
    updateInfoWallets();
}

void DapWalletsManagerBase::setBackgroundUpdateKey()
{
    if(m_fullUpdateTimer)
    {
        delete m_fullUpdateTimer;
    }
    m_fullUpdateTimer = new QTimer();
    connect(m_fullUpdateTimer, &QTimer::timeout, this, &DapWalletsManagerBase::fullUpdate);
    m_fullUpdateTimer->start(FULL_TIMEOUT_UPDATE);
}

void DapWalletsManagerBase::setAuthtorizedList(QStringList list)
{
    m_authtorizedList = list;
}

void DapWalletsManagerBase::fullUpdate()
{
    m_updatePending = true;
    
    if(!m_walletsInfo.isEmpty())
    {
        m_updateType = UpdateType::All;
        updateInfoWallets();
    }
    else
    {
        // No wallets to update, emit signal immediately
        m_updatePending = false;
        emit allWalletsInfoUpdated();
    }
}

void DapWalletsManagerBase::startBackgroundUpdate()
{
    if(m_fullUpdateTimer)
    {
        m_fullUpdateTimer->stop();
        delete m_fullUpdateTimer;
    }
    m_fullUpdateTimer = new QTimer();
    connect(m_fullUpdateTimer, &QTimer::timeout, this, &DapWalletsManagerBase::fullUpdate);

    m_fullUpdateTimer->start(FULL_TIMEOUT_UPDATE);
    fullUpdate();
}

void DapWalletsManagerBase::stopBackgroundUpdate()
{
    if(m_fullUpdateTimer)
    {
        m_fullUpdateTimer->stop();
        delete m_fullUpdateTimer;
        m_fullUpdateTimer = nullptr;
    }
}

void DapWalletsManagerBase::updateCurrentWallet()
{
    if(!m_priorityWallet.isEmpty() && m_requestInfoWalletsName.isEmpty())
    {
        clearRequestData();
        auto netList = m_dataManager->getNetworkList();

        if(netList.isEmpty())
        {
            return;
        }
        if(m_walletsInfo.value(m_priorityWallet).status == Dap::WalletStatus::NON_ACTIVE_KEY)
        {
            return;
        }

        if(m_walletsInfo.value(m_priorityWallet).walletInfo.isEmpty())
        {
            m_requestInfoWalletsName.append(m_priorityWallet);
        }
        else
        {
            m_requestInfoWalletsName = m_walletsInfo.keys();
            m_requestInfoWalletsName.append(m_priorityWallet);
        }
        m_lastRequestInfoNetworkName.append(netList.first());

        requestWalletInfo(m_requestInfoWalletsName.last(), m_lastRequestInfoNetworkName.last());
    }
}

void DapWalletsManagerBase::netListChangedSlot()
{
    DapAbstractDataManager::netListChangedSlot();
    const QStringList currentNetworkList = m_dataManager->getNetworkList();

    bool hasChanges = false;

    for(auto walletIt = m_walletsInfo.begin(); walletIt != m_walletsInfo.end(); ++walletIt)
    {
        const QString &walletName = walletIt.key();
        CommonWallet::WalletInfo &walletInfo = walletIt.value();

        QStringList walletNetworks = walletInfo.walletInfo.keys();

        for(const QString &networkName : walletNetworks)
        {
            if(!currentNetworkList.contains(networkName))
            {
                walletInfo.walletInfo.remove(networkName);
                hasChanges = true;

                qDebug() << "[DapWalletsManagerBase] Removed network" << networkName
                         << "from wallet" << walletName << "as it no longer exists in network list";
            }
        }
    }

    if(hasChanges)
    {
        sendWalletListChanged();
        qDebug() << "[DapWalletsManagerBase] Wallet networks synchronized with current network list";
    }
}

void DapWalletsManagerBase::updateInfoWallets(const QString &walletName)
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

    if((m_priorityWallet.isEmpty() && m_updateType == UpdateType::SINGLE) || m_walletsInfo.isEmpty())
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

    auto walletList = getActiveWalletList();

    if(m_requestInfoWalletsName.isEmpty() || m_lastRequestInfoNetworkName.isEmpty())
    {
        if(m_updateType == UpdateType::SINGLE)
        {
            if(walletList.contains(m_priorityWallet))
            {
                m_requestInfoWalletsName.append(m_priorityWallet);
            }
            else
            {
                walletsUpdated();
                return;
            }
        }
        else if(m_updateType == UpdateType::SINGLE_INFO_UPDATE)
        {
            // For SINGLE_INFO_UPDATE, process all active wallets
            for(const auto &wallet : walletList)
            {
                if(!m_requestInfoWalletsName.contains(wallet))
                {
                    m_requestInfoWalletsName.append(wallet);
                    break;
                }
            }
            if(m_requestInfoWalletsName.isEmpty())
            {
                walletsUpdated();
                return;
            }
        }
        else // All type
        {
            for(const auto &wallet : m_authtorizedList)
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
            if(m_requestInfoWalletsName.isEmpty() ||
                (m_requestInfoWalletsName.size() <= m_walletsInfo.size() && !walletList.contains(m_requestInfoWalletsName.last())))
            {
                clearRequestData();
                m_timerUpdateWallet->start(TIME_WALLET_INFO_UPDATE);
                return;
            }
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
        for(const auto &net : std::as_const(netList))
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
            emit walletInfoUpdated(m_requestInfoWalletsName.last());
            if(m_updateType == UpdateType::SINGLE)
            {
                walletsUpdated();
                return;
            }
            else if(m_updateType == UpdateType::SINGLE_INFO_UPDATE)
            {
                m_lastRequestInfoNetworkName.clear();
                m_lastRequestInfoNetworkName.append(netList[0]);

                // For SINGLE_INFO_UPDATE, check if we have processed all active wallets
                if(m_requestInfoWalletsName.size() < walletList.size())
                {
                    for(const auto &wallet : walletList)
                    {
                        if(!m_requestInfoWalletsName.contains(wallet))
                        {
                            m_requestInfoWalletsName.append(wallet);
                            break;
                        }
                    }
                }
                else
                {
                    walletsUpdated();
                    return;
                }
            }
            else // All type
            {
                m_lastRequestInfoNetworkName.clear();
                m_lastRequestInfoNetworkName.append(netList[0]);

                if(m_requestInfoWalletsName.size() < m_authtorizedList.size())
                {
                    for(const auto &wallet : m_authtorizedList)
                    {
                        if(!walletList.contains(wallet))
                        {
                            if(!m_requestInfoWalletsName.contains(wallet))
                            {
                                m_requestInfoWalletsName.append(wallet);
                            }
                            continue;
                        }
                        if(!m_requestInfoWalletsName.contains(wallet))
                        {
                            if(!m_requestInfoWalletsName.contains(wallet))
                            {
                                m_requestInfoWalletsName.append(wallet);
                            }
                            break;
                        }
                    }
                    if(m_requestInfoWalletsName.size() <= m_authtorizedList.size() && !walletList.contains(m_requestInfoWalletsName.last()))
                    {
                        walletsUpdated();
                        return;
                    }
                }
                else
                {
                    walletsUpdated();
                    return;
                }
            }
        }
    }

    requestWalletInfo(m_requestInfoWalletsName.last(), m_lastRequestInfoNetworkName.last());
}

void DapWalletsManagerBase::rcvWalletInfoBase(const QVariant &rcvData)
{
    if(!m_isRequestInfo)
    {
        return;
    }

    auto byteArrayData = DapCommonMethods::convertJsonResult(rcvData.toByteArray());
    QJsonDocument document = QJsonDocument::fromJson(byteArrayData);
    m_isRequestInfo = false;
    if(document.isNull() || document.isEmpty())
    {
        return;
    }

    QJsonObject inObject = document.object();

    QString walletName = inObject.value(Dap::JsonKeys::WALLET_NAME).toString();
    QString networkName = inObject.value(Dap::JsonKeys::NETWORK_NAME).toString();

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
    netInfo.lastUpdated = QDateTime::currentMSecsSinceEpoch();

    if(!m_walletsInfo.contains(walletName))
    {
        qWarning() << "[DapWalletsManagerBase] The list does not contain a wallet with the name " << walletName;
        return;
    }

    auto &wallet = m_walletsInfo[walletName];

    // Extract public key hash from address if not already set
    if(wallet.publicKeyHash.isEmpty() && !netWalletAddress.isEmpty())
    {
        QString publicKeyHash = QString::fromStdString(DapWalletInterface::getPublicKeyHashFromAddress(netWalletAddress.toStdString()));
        if (!publicKeyHash.isEmpty())
        {
            wallet.publicKeyHash = publicKeyHash;
            qDebug() << QString("[DapWalletsManagerBase] Extracted public key hash for wallet %1: %2")
                            .arg(walletName, publicKeyHash);
        }
    }

    if(!wallet.walletInfo.contains(networkName))
    {
        wallet.isLoad = true;
        wallet.walletInfo.insert(networkName, netInfo);
        emit walletInfoChanged(m_walletsInfo.value(walletName), networkName);
    }
    else
    {
        bool isUpdateNetwork = false;
        auto &network = wallet.walletInfo[networkName];
        auto getListToken = [](const QList<CommonWallet::WalletTokensInfo> &list) -> QStringList
        {
            QStringList result;
            for(auto &item : list)
            {
                result.append(item.tokenName);
            }
            return result;
        };
        QStringList newItem = getListToken(netInfo.networkInfo);
        QStringList currItem = getListToken(network.networkInfo);

        QStringList toAppToken = DapCommonMethods::getDifference(newItem, currItem);

        for(auto &newItem : netInfo.networkInfo)
        {
            if(toAppToken.contains(newItem.tokenName))
            {
                network.networkInfo.append(newItem);
                isUpdateNetwork = true;
                continue;
            }
            for(auto &item : network.networkInfo)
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

        // Always update lastUpdated timestamp on successful receive
        wallet.walletInfo[networkName].lastUpdated = netInfo.lastUpdated;

        if(isUpdateNetwork)
        {        
            emit walletInfoChanged(m_walletsInfo.value(walletName), networkName);
        }
    }
    updateInfoWallets();
}
