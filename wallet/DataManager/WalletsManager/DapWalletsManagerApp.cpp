#include "DapWalletsManagerApp.h"
#include "DapServiceControllerBase.h"
#include "DapDataManager.h"
#include <QMap>
#include "DapTransactionQueueController.h"
#include "Factory/DapTaskRunner.h"
#include "Factory/OperationContextBuilder.h"
#include "DapWalletInterface.h"

DapWalletsManagerApp::DapWalletsManagerApp(DapDataManager *dataManager, const QString &priorityPath, const QString &migratePath, const QStringList &otherPath)
    : DapWalletsManagerBase(dataManager), m_walletsListTimer(new QTimer()), m_timerAlarmUpdateWallet(new QTimer())
{
    setWalletPaths(priorityPath, migratePath, otherPath);
    // Timer connections only - no commands here!
    connect(m_walletsListTimer, &QTimer::timeout, this, &DapWalletsManagerApp::updateListWallets, Qt::QueuedConnection);
    connect(m_timerUpdateWallet, &QTimer::timeout, this, &DapWalletsManagerApp::updateCurrentWallet);
    connect(m_timerAlarmUpdateWallet, &QTimer::timeout, this, &DapWalletsManagerApp::alarmTimerSlot, Qt::QueuedConnection);
    // NOTE: updateListWallets() and timer start moved to startPolling()
}

void DapWalletsManagerApp::startPolling()
{
    qInfo() << "[DapWalletsManagerApp] Starting wallet polling";
    updateListWallets();
    m_walletsListTimer->start(TIME_WALLET_LIST_UPDATE);
}

void DapWalletsManagerApp::netListChangedSlot()
{
    DapWalletsManagerBase::netListChangedSlot();
    updateAddressWallets();
}

void DapWalletsManagerApp::walletsListReceived(const QVariant &rcvData)
{
    auto byteArrayData = DapCommonMethods::convertJsonResult(rcvData.toByteArray());

    if (m_walletListCash == byteArrayData)
    {
        return;
    }
    m_walletListCash = byteArrayData;

    if (!m_isFirstRespond)
        m_isFirstRespond = true;

    QJsonDocument document = QJsonDocument::fromJson(byteArrayData);
    if (document.isNull() || document.isEmpty())
    {
        return;
    }

    QJsonArray walletArray = document.array();

    struct infoWallet
    {
        QString status = "";
        QString path = "";
        QString publicKeyHash = "";
        QString walletSign = "";
        bool isSignDeprecated = false;
    };

    bool isListUpdate = false;
    //   walletName path
    QMap<QString, infoWallet> newListWallet;
    QVariantList doubleWalletArray;

    for (const QJsonValue &value : std::as_const(walletArray))
    {
        QJsonObject tmpObject = value.toObject();
        if (!tmpObject.contains(Dap::JsonKeys::NAME) || !tmpObject.contains(Dap::JsonKeys::PATH))
        {
            continue;
        }

        QString walletName = tmpObject.value(Dap::JsonKeys::NAME).toString();
        if (walletName.isEmpty())
        {
            continue;
        }
        QString path = tmpObject.value(Dap::JsonKeys::PATH).toString();
        QString status = tmpObject.value(Dap::JsonKeys::STATUS).toString();
        QString publicKeyHash = tmpObject.value("publicKeyHash").toString();
        QString walletSign = tmpObject.value(Dap::JsonKeys::SIGNS).toString();
        bool isSignDeprecated = tmpObject.value(Dap::JsonKeys::SIGN_DEPRICATED).toBool();
        if (newListWallet.contains(walletName))
        {
            if (path == m_priorityPath)
            {
                newListWallet.insert(walletName, {status, path, publicKeyHash, walletSign, isSignDeprecated});
            }
            else
            {
                QString oldPath = newListWallet.value(walletName).path;
                qDebug() << QString("[DapWalletsManagerApp] We already have a wallet with a non-priority path and we are leaving it. Wallet: %1 path: %2")
                                .arg(walletName, path);
                continue;
            }
        }
        else
        {
            newListWallet.insert(walletName, {status, path, publicKeyHash, walletSign, isSignDeprecated});
        }
    }

    auto addNewWallet = [this](const QString &walletName, const QString &status, const QString &path, const QString &publicKeyHash, const QString &walletSign, bool isSignDeprecated)
    {
        CommonWallet::WalletInfo tmpWallet;
        tmpWallet.walletName = walletName;
        tmpWallet.path = path;
        tmpWallet.status = status;
        tmpWallet.publicKeyHash = publicKeyHash;
        tmpWallet.walletSign = walletSign;
        tmpWallet.isSignDeprecated = isSignDeprecated;
        tmpWallet.isMigrate = (tmpWallet.path == m_migratePath);
        m_walletsInfo.insert(walletName, std::move(tmpWallet));
    };
    for (const auto &walletName : newListWallet.keys())
    {
        if (m_walletsInfo.contains(walletName))
        {
            auto &walletInfo = m_walletsInfo[walletName];
            if (newListWallet.value(walletName).path != walletInfo.path)
            {
                m_walletsInfo.remove(walletName);
                addNewWallet(walletName, newListWallet.value(walletName).status, newListWallet.value(walletName).path,
                             newListWallet.value(walletName).publicKeyHash, newListWallet.value(walletName).walletSign
                             ,newListWallet.value(walletName).isSignDeprecated);
                isListUpdate = true;
                continue;
            }
            if (newListWallet.value(walletName).status != walletInfo.status)
            {
                walletInfo.status = newListWallet.value(walletName).status;
                if (walletInfo.status == Dap::WalletStatus::NON_ACTIVE_KEY && !walletInfo.walletInfo.isEmpty())
                {
                    walletInfo.walletInfo.clear();
                }
                emit walletStatusChanged(walletName);
                emit walletInfoChanged(walletInfo);
            }
        }
        else
        {
            addNewWallet(walletName, newListWallet.value(walletName).status, newListWallet.value(walletName).path,
                         newListWallet.value(walletName).publicKeyHash, newListWallet.value(walletName).walletSign
                         ,newListWallet.value(walletName).isSignDeprecated);
            isListUpdate = true;
        }
    }

    QStringList curListWallet = m_walletsInfo.keys();
    if (!DapCommonMethods::isEqualStringList(newListWallet.keys(), curListWallet))
    {
        QStringList toRemoveList = DapCommonMethods::getDifference(curListWallet, newListWallet.keys());
        for (const auto &wallet : std::as_const(toRemoveList))
        {
            m_walletsInfo.remove(wallet);
            isListUpdate = true;
        }
    }

    updateWalletModel();

    sendIsFirstUpdate();

    if (isListUpdate)
    {
        clearRequestData();
        sendWalletListChanged();
    }
    updateAddressWallets();
}

void DapWalletsManagerApp::setIsLoad(CommonWallet::WalletInfo &wallet, bool isLoad)
{
    if (wallet.isLoad != isLoad)
    {
        wallet.isLoad = isLoad;
        emit walletInfoChanged(wallet);
    }
}

void DapWalletsManagerApp::clearRequestData()
{
    m_requestInfoWalletsName.clear();
    m_lastRequestInfoNetworkName.clear();
    m_isRequestInfo = false;
}

void DapWalletsManagerApp::walletsUpdated()
{
    m_isSingleInfoUpdateAddressPhase = false;
    DapWalletsManagerBase::walletsUpdated();
}

bool DapWalletsManagerApp::areAllActiveWalletsAddressesLoaded() const
{
    const auto walletList = getActiveWalletList();
    auto netList = m_dataManager->getNetworkList();

    for (const auto &walletName : walletList)
    {
        if (!m_walletsInfo.contains(walletName))
        {
            continue;
        }
        for (const auto &network : netList)
        {
            if (!m_walletsInfo[walletName].walletInfo.contains(network) ||
                m_walletsInfo[walletName].walletInfo[network].address.isEmpty())
            {
                return false;
            }
        }
    }
    return true;
}

void DapWalletsManagerApp::updateAddressWallets()
{
    QString currWallet = m_priorityWallet;
    auto netList = m_dataManager->getNetworkList();

    auto addNetworkToWallet = [](QMap<QString, CommonWallet::WalletNetworkInfo> &list, const QString &network)
    {
        CommonWallet::WalletNetworkInfo info;
        info.network = network;
        list.insert(network, std::move(info));
    };

    if (!currWallet.isEmpty() && m_walletsInfo.contains(currWallet))
    {
        if (m_walletsInfo.value(currWallet).status != Dap::WalletStatus::NON_ACTIVE_KEY)
        {
            auto &netsInfo = m_walletsInfo[currWallet].walletInfo;
            if ((netsInfo.isEmpty() && !netList.isEmpty()) || !DapCommonMethods::isEqualStringList(netsInfo.keys(), netList))
            {
                for (const auto &net : std::as_const(netList))
                {
                    addNetworkToWallet(netsInfo, net);
                }
                requestWalletAddress(currWallet, m_walletsInfo[currWallet].path, m_walletsInfo[currWallet].walletInfo.keys());
                return;
            }
            else if (!netsInfo.isEmpty())
            {
                for (const auto &item : std::as_const(netsInfo))
                {
                    if (item.address.isEmpty())
                    {
                        requestWalletAddress(currWallet, m_walletsInfo[currWallet].path, m_walletsInfo[currWallet].walletInfo.keys());
                        return;
                    }
                }
            }
        }
        else if (!m_walletsInfo.value(currWallet).walletInfo.isEmpty())
        {
            m_walletsInfo[currWallet].walletInfo.clear();
        }
    }

    auto walletList = getActiveWalletList();

    for (const auto &wallet : walletList)
    {
        auto &netInfoArray = m_walletsInfo[wallet].walletInfo;
        if (netInfoArray.isEmpty() || !DapCommonMethods::isEqualStringList(netInfoArray.keys(), netList))
        {
            for (const auto &network : netList)
            {
                addNetworkToWallet(netInfoArray, network);
            }
        }
        for (const auto &netInfo : netInfoArray)
        {
            if (netInfo.address.isEmpty())
            {
                requestWalletAddress(wallet, m_walletsInfo.value(wallet).path, netInfoArray.keys());
                return;
            }
        }
    }
}

void DapWalletsManagerApp::rcvWalletAddress(const QVariant &rcvData)
{
    auto byteArrayData = DapCommonMethods::convertJsonResult(rcvData.toByteArray());
    QJsonDocument document = QJsonDocument::fromJson(byteArrayData);

    if (document.isNull() || document.isEmpty())
    {
        qDebug() << "DapWalletsManagerApp::rcvWalletAddress stop1";
        return;
    }

    QJsonObject inObject = document.object();
    QString walletName = inObject.value(Dap::KeysParam::WALLET_NAME).toString();
    QJsonArray netArray = inObject.value(Dap::KeysParam::RESULT_ARRAY).toArray();
    if (netArray.isEmpty())
    {
        qWarning() << "[DapWalletsManagerApp][rcvWalletAddress] The wallet addresses were not found. wallet: " << walletName;
        QJsonDocument replyDoc = QJsonDocument::fromJson(rcvData.toByteArray());
        QJsonObject replyObj = replyDoc.object();
        if (replyObj.contains(Dap::JsonKeys::ERROR_KEY))
        {
            QJsonObject resultObj = replyObj.value(Dap::JsonKeys::ERROR_KEY).toObject();
            if (resultObj.contains(Dap::JsonKeys::STATUS))
            {
                int status = resultObj.value(Dap::JsonKeys::STATUS).toInt();
                if (status == 2)
                {
                    m_walletsInfo.remove(walletName);
                    qWarning() << QString("Wallet %1 was delet from list.").arg(walletName);
                }
            }
        }

        updateAddressWallets();
        qDebug() << "DapWalletsManagerApp::rcvWalletAddress stop2";
        return;
    }
    bool isUpdated = false;
    for (const auto &itemValue : netArray)
    {
        auto item = itemValue.toObject();
        QString networkName = item.value(Dap::KeysParam::NETWORK_NAME).toString();
        QString address = item.value(Dap::KeysParam::WALLET_ADDRESS).toString();
        if (m_walletsInfo.contains(walletName))
        {
            if (m_walletsInfo.value(walletName).walletInfo.contains(networkName))
            {
                auto &netInfo = m_walletsInfo[walletName].walletInfo[networkName];
                if (netInfo.address.isEmpty())
                {
                    netInfo.address = address;

                    // Extract public key hash from address if not already set
                    if (m_walletsInfo[walletName].publicKeyHash.isEmpty() && !address.isEmpty())
                    {
                        QString publicKeyHash = DapWalletInterface::getPublicKeyHashFromAddress(address);
                        if (!publicKeyHash.isEmpty())
                        {
                            m_walletsInfo[walletName].publicKeyHash = publicKeyHash;
                            qDebug() << QString("[DapWalletsManagerApp] Extracted public key hash for wallet %1: %2")
                                            .arg(walletName, publicKeyHash);
                        }
                    }

                    setIsLoad(m_walletsInfo[walletName], true);
                    emit walletInfoChanged(m_walletsInfo.value(walletName), networkName);
                    isUpdated = true;
                }
            }
        }
    }

    if (m_walletsInfo.contains(m_priorityWallet) && m_priorityWallet == walletName && isUpdated)
    {
        clearRequestData();
        updateInfoWallets(m_priorityWallet);
    }

    updateAddressWallets();

    // For SINGLE_INFO_UPDATE, check if all active wallets have addresses loaded
    if (m_updateType == UpdateType::SINGLE_INFO_UPDATE && !m_isSingleInfoUpdateAddressPhase)
    {
        if (areAllActiveWalletsAddressesLoaded())
        {
            m_isSingleInfoUpdateAddressPhase = true;
            clearRequestData();
            updateInfoWallets();
        }
    }
}

void DapWalletsManagerApp::rcvWalletInfo(const QVariant &rcvData)
{
    m_timerAlarmUpdateWallet->stop();
    rcvWalletInfoBase(rcvData);
}

void DapWalletsManagerApp::alarmTimerSlot()
{
    if (!m_lastRequestInfoNetworkName.isEmpty())
    {
        qDebug() << QString("[DapWalletsManagerApp] ALARM The waiting time for requesting information about wallet %1 of network %2 has been exceeded.")
                        .arg(m_priorityWallet, m_lastRequestInfoNetworkName.last());
    }
    else
    {
        qDebug() << QString("[DapWalletsManagerApp] ALARM The waiting time for requesting information about wallet.");
    }
    if (!m_isRequestInfo)
    {
        return;
    }
    m_isRequestInfo = false;
    m_timerAlarmUpdateWallet->stop();
    updateInfoWallets();
}

void DapWalletsManagerApp::updateWalletModel()
{
    auto netList = m_dataManager->getNetworkList();

    for (auto &wallet : m_walletsInfo)
    {
        bool isUpdate = false;
        auto currentNets = wallet.walletInfo.keys();
        if (wallet.status == Dap::WalletStatus::NON_ACTIVE_KEY || DapCommonMethods::isEqualStringList(currentNets, netList))
        {
            continue;
        }
        QStringList toAppendList = DapCommonMethods::getDifference(netList, currentNets);
        QStringList toRemoveList = DapCommonMethods::getDifference(currentNets, netList);
        for (const auto &network : toAppendList)
        {
            CommonWallet::WalletNetworkInfo info;
            info.network = network;
            wallet.walletInfo.insert(network, std::move(info));
            isUpdate = true;
        }
        for (const auto &network : toRemoveList)
        {
            wallet.walletInfo.remove(network);
            isUpdate = true;
        }
        if (isUpdate)
        {
            emit walletInfoChanged(wallet);
        }
    }
}

void DapWalletsManagerApp::updateAllWalletsInfo()
{
    if (m_walletsInfo.isEmpty())
    {
        return;
    }

    clearRequestData();
    m_updateType = UpdateType::SINGLE_INFO_UPDATE;

    if (areAllActiveWalletsAddressesLoaded())
    {
        updateInfoWallets();
    }
    else
    {
        updateAddressWallets();
    }
}

void DapWalletsManagerApp::setWalletPaths(const QString &priorityPath, const QString &migratePath, const QStringList &otherPath)
{
    Q_ASSERT_X(!priorityPath.isEmpty(), "DapWalletsManagerApp", "No wallet path to set");
    m_priorityPath = priorityPath;
    m_migratePath = migratePath;
    m_otherPaths = otherPath;
}

void DapWalletsManagerApp::cleareData()
{
    m_walletsInfo.clear();
    m_walletListCash.clear();
    m_lastRequestInfoNetworkName.clear();
    m_isRequestInfo = false;
    m_isFirstRespond = false;
}

void DapWalletsManagerApp::updateData()
{
    updateListWallets();
    m_walletsListTimer->start(TIME_WALLET_LIST_UPDATE);
}

void DapWalletsManagerApp::updateListWallets()
{
    const auto& config = nodeConfig();
    
    // Guard: Don't execute if nodeConfig is not valid (system not ready)
    if (!config.isValid()) {
        qWarning() << "[DapWalletsManagerApp] Cannot update wallets list: nodeConfig is invalid, waiting for system ready";
        return;
    }

    QStringList pathList;
    Q_ASSERT_X(!m_priorityPath.isEmpty(), "DapWalletsManagerApp", "No wallet path");
    pathList.append(m_priorityPath);
    pathList.append(m_migratePath);
    pathList.append(m_otherPaths);

    // Only command-specific params - routing info in context
    QVariantMap request = {{Dap::KeysParam::PATH_LIST, std::move(pathList)}};

    auto [ctx, session] = CommandExecution::OperationContextBuilder::create("DapGetListWalletsAppCommand")
        .withSystemSession()
        .withParams(request)
        .withNodeUrl(config.nodeUrl)
        .withNodeMode(config.nodeMode)
        .build();
    QPointer<DapWalletsManagerApp> self = this;
    DapTaskRunner::runWithContext("DapGetListWalletsAppCommand", request, ctx, session,
        [self](const QVariant& result) { if (self) self->walletsListReceived(result); });
}

void DapWalletsManagerApp::requestWalletInfo(const QString &walletName, const QString &network)
{
    QString address = m_walletsInfo.value(walletName).walletInfo.value(network).address;
    if (address.isEmpty())
    {
        qDebug() << "[DapWalletsManagerApp] [requestWalletInfo] Unexpected problem, the address was not received earlier. Requesting it again.";
        return;
    }
    m_isRequestInfo = true;
    const auto& config = nodeConfig();
    
    // Only command-specific params - routing info in context
    QVariantMap request = {
        {Dap::KeysParam::WALLET_NAME, walletName},
        {Dap::KeysParam::WALLET_ADDRESS, address},
        {Dap::KeysParam::NETWORK_NAME, network}
    };

    DapTransactionQueueController *controller = DapTransactionQueueController::getTransactionController();
    
    auto [ctx, session] = CommandExecution::OperationContextBuilder::create("DapGetWalletInfoQueueCommand")
        .withSystemSession()
        .withParams(request)
        .withNodeUrl(config.nodeUrl)
        .withNodeMode(config.nodeMode)
        .build();
    QPointer<DapWalletsManagerApp> self = this;
    DapTaskRunner::runWithContext("DapGetWalletInfoQueueCommand", request, ctx, session,
        [self](const QVariant& result) { if (self) self->rcvWalletInfo(result); },
        controller ? controller : nullptr);

    m_timerAlarmUpdateWallet->start(TIME_ALARM_REQUEST);
}

void DapWalletsManagerApp::requestWalletAddress(const QString &walletName, const QString &path, const QStringList &netList)
{
    const auto& config = nodeConfig();
    
    // Only command-specific params - routing info in context
    QVariantMap request = {
        {Dap::KeysParam::NETWORK_LIST, netList},
        {Dap::KeysParam::WALLET_PATH, path},
        {Dap::KeysParam::WALLET_NAME, walletName}
    };

    auto [ctx, session] = CommandExecution::OperationContextBuilder::create("DapGetWalletAddressCommand")
        .withSystemSession()
        .withParams(request)
        .withNodeUrl(config.nodeUrl)
        .withNodeMode(config.nodeMode)
        .build();
    QPointer<DapWalletsManagerApp> self = this;
    DapTaskRunner::runWithContext("DapGetWalletAddressCommand", request, ctx, session,
        [self](const QVariant& result) { if (self) self->rcvWalletAddress(result); });
}

void DapWalletsManagerApp::clearAndUpdateDataSlot()
{
    m_walletsInfo.clear();
    m_walletsListTimer->stop();
    m_timerUpdateWallet->stop();
    m_timerAlarmUpdateWallet->stop();
    m_walletListCash.clear();
    m_lastRequestInfoNetworkName.clear();
    m_isRequestInfo = false;

    updateListWallets();
    m_walletsListTimer->start(TIME_WALLET_LIST_UPDATE);
}
