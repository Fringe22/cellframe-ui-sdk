#include "DapWalletsManagerApp.h"
#include "DapServiceControllerBase.h"
#include "DapDataManager.h"
#include <QMap>
#include "DapTransactionQueueController.h"
#include "Factory/DapTaskRunner.h"

DapWalletsManagerApp::DapWalletsManagerApp(DapDataManager *dataManager, const QString &priorityPath, const QString &migratePath, const QStringList &otherPath)
    : DapWalletsManagerBase(dataManager)
    , m_walletsListTimer(new QTimer())
    , m_timerUpdateWallet(new QTimer())
    , m_timerAlarmUpdateWallet(new QTimer())
{
    setWalletPaths(priorityPath, migratePath, otherPath);
    // connect(m_serviceController, &DapServiceControllerBase::sigUpdateData, this, &DapWalletsManagerApp::clearAndUpdateDataSlot);
    connect(m_walletsListTimer, &QTimer::timeout, this, &DapWalletsManagerApp::updateListWallets, Qt::QueuedConnection);
    connect(m_timerUpdateWallet, &QTimer::timeout, this, &DapWalletsManagerApp::updateInfoWalletPriority);

    connect(m_timerAlarmUpdateWallet, &QTimer::timeout, this, &DapWalletsManagerApp::alarmTimerSlot, Qt::QueuedConnection);
    updateListWallets();
    m_walletsListTimer->start(TIME_WALLET_LIST_UPDATE);
}

void DapWalletsManagerApp::updateInfoWalletPriority()
{
    if(!m_priorityWallet.isEmpty())
    {
        clearRequestData();
        for(const auto& wallet: m_walletsInfo.keys())
        {
            if(wallet != m_priorityWallet)
            {
                m_requestInfoWalletsName.append(wallet);
            }
        }
        m_requestInfoWalletsName.append(m_priorityWallet);

        auto netList = m_dataManager->getNetworkList();
        if(netList.isEmpty())
        {
            return;
        }
        m_lastRequestInfoNetworkName.append(netList.first());
        QString address = m_walletsInfo.value(m_requestInfoWalletsName.last())
                              .walletInfo.value(m_lastRequestInfoNetworkName.last()).address;
        requestWalletInfo(m_requestInfoWalletsName.last(), address, m_lastRequestInfoNetworkName.last());
    }
}

void DapWalletsManagerApp::netListChangedSlot()
{
    DapWalletsManagerBase::netListChangedSlot();
    updateAddressWallets();
}

void DapWalletsManagerApp::walletsListReceived(const QVariant &rcvData)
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

    struct infoWallet
    {
        QString status = "";
        QString path = "";
    };

    bool isListUpdate = false;
    //   walletName path
    QMap<QString, infoWallet> newListWallet;
    QVariantList doubleWalletArray;

    for(const QJsonValue &value: std::as_const(walletArray))
    {
        QJsonObject tmpObject = value.toObject();
        if(!tmpObject.contains(Dap::JsonKeys::NAME) || !tmpObject.contains(Dap::JsonKeys::PATH))
        {
            continue;
        }

        QString walletName = tmpObject.value(Dap::JsonKeys::NAME).toString();
        if(walletName.isEmpty())
        {
            continue;
        }
        QString path = tmpObject.value(Dap::JsonKeys::PATH).toString();
        QString status = tmpObject.value(Dap::JsonKeys::STATUS).toString();
        if(newListWallet.contains(walletName))
        {
            if(path == m_priorityPath)
            {
                newListWallet.insert(walletName, {status, path});
            }
            else
            {
                QString oldPath = newListWallet.value(walletName).path;
                qDebug() << QString("[DapWalletsManagerApp] We already have a wallet with a non-priority path and we are leaving it. Wallet: %1 path: %2")
                    .arg(walletName,path);
                continue;
            }
        }
        else
        {
            newListWallet.insert(walletName, {status, path});
        }
    }

    auto addNewWallet = [this] (const QString& walletName, const QString& status, const QString& path)
    {
        CommonWallet::WalletInfo tmpWallet;
        tmpWallet.walletName = walletName;
        tmpWallet.path = path;
        tmpWallet.status = status;
        tmpWallet.isMigrate = (tmpWallet.path == m_migratePath);
        m_walletsInfo.insert(walletName, std::move(tmpWallet));
    };
    for(const auto& walletName: newListWallet.keys())
    {
        if(m_walletsInfo.contains(walletName))
        {
            auto& walletInfo = m_walletsInfo[walletName];
            if(newListWallet.value(walletName).path != walletInfo.path)
            {
                m_walletsInfo.remove(walletName);
                addNewWallet(walletName, newListWallet.value(walletName).status, newListWallet.value(walletName).path);
                isListUpdate = true;
                continue;
            }
            if(newListWallet.value(walletName).status != walletInfo.status)
            {
                walletInfo.status = newListWallet.value(walletName).status;
                if(walletInfo.status == Dap::WalletStatus::NON_ACTIVE_KEY && !walletInfo.walletInfo.isEmpty())
                {
                    walletInfo.walletInfo.clear();
                }
                else if(walletInfo.status != Dap::WalletStatus::NON_ACTIVE_KEY && walletInfo.walletInfo.isEmpty())
                {
                    isListUpdate = true;
                }
                emit walletInfoChanged(walletInfo);
            }
        }
        else
        {   addNewWallet(walletName, newListWallet.value(walletName).status, newListWallet.value(walletName).path);
            isListUpdate = true;
        }
    }

    QStringList curListWallet = m_walletsInfo.keys();
    if(!DapCommonMethods::isEqualStringList(newListWallet.keys(), curListWallet))
    {
        QStringList toRemoveList = DapCommonMethods::getDifference(curListWallet, newListWallet.keys());
        for(const auto& wallet: std::as_const(toRemoveList))
        {
            m_walletsInfo.remove(wallet);
            isListUpdate = true;
        }
    }

    updateWalletModel();

    sendIsFirstUpdate();

    if(isListUpdate)
    {
        clearRequestData();
        sendWalletListChanged();
    }
    updateAddressWallets();
}


void DapWalletsManagerApp::setIsLoad(CommonWallet::WalletInfo& wallet, bool isLoad)
{
    if(wallet.isLoad != isLoad)
    {
        wallet.isLoad = isLoad;
        emit walletInfoChanged(wallet);
        // sendWalletListChanged();
    }
}

QStringList DapWalletsManagerApp::getActiveWalletList()
{
    QStringList walletList = m_walletsInfo.keys();

    auto iterator = walletList.begin();
    while (iterator != walletList.end()) {
        if (m_walletsInfo.value(*iterator).status == Dap::WalletStatus::NON_ACTIVE_KEY)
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

void DapWalletsManagerApp::clearRequestData()
{
    m_lastRequestInfoNetworkName.clear();
    m_requestInfoWalletsName.clear();
    m_isRequestInfo = false;
}

void DapWalletsManagerApp::updateAddressWallets()
{
    QString currWallet = m_priorityWallet;
    auto netList = m_dataManager->getNetworkList();

    auto addNetworkToWallet = [](QMap<QString, CommonWallet::WalletNetworkInfo>& list, const QString& network)
    {
        CommonWallet::WalletNetworkInfo info;
        info.network = network;
        list.insert(network, std::move(info));
    };

    if(!currWallet.isEmpty() && m_walletsInfo.contains(currWallet))
    {
        if(m_walletsInfo.value(currWallet).status != Dap::WalletStatus::NON_ACTIVE_KEY)
        {
            auto& netsInfo = m_walletsInfo[currWallet].walletInfo;
            if((netsInfo.isEmpty() && !netList.isEmpty()) || !DapCommonMethods::isEqualStringList(netsInfo.keys(), netList))
            {
                for(const auto& net: std::as_const(netList))
                {
                    addNetworkToWallet(netsInfo, net);
                }
                requestWalletAddress(currWallet, m_walletsInfo[currWallet].path, m_walletsInfo[currWallet].walletInfo.keys());
                return;
            }
            else if(!netsInfo.isEmpty())
            {
                for(const auto& item: std::as_const(netsInfo))
                {
                    if(item.address.isEmpty())
                    {
                        requestWalletAddress(currWallet, m_walletsInfo[currWallet].path, m_walletsInfo[currWallet].walletInfo.keys());
                        return;
                    }
                }
            }
        }
        else if(!m_walletsInfo.value(currWallet).walletInfo.isEmpty())
        {
            m_walletsInfo[currWallet].walletInfo.clear();
        }
    }

    auto walletList = getActiveWalletList();

    for(const auto& wallet: walletList)
    {
        auto& netInfoArray = m_walletsInfo[wallet].walletInfo;
        if(netInfoArray.isEmpty() || !DapCommonMethods::isEqualStringList(netInfoArray.keys(), netList))
        {
            for(const auto& network : netList)
            {
                addNetworkToWallet(netInfoArray, network);
            }
        }
        for(const auto& netInfo: netInfoArray)
        {
            if(netInfo.address.isEmpty())
            {
                requestWalletAddress(wallet, m_walletsInfo.value(wallet).path, netInfoArray.keys());
                return;
            }
        }
    }
    // updateInfoWallets();
}

void DapWalletsManagerApp::updateInfoWallets(const QString &walletName)
{
    if(!walletName.isEmpty() && walletName != m_priorityWallet)
    {
        m_priorityWallet = walletName;
        m_timerUpdateWallet->stop();

        updateInfoWalletPriority();
        return;
    }
    if(m_isRequestInfo)
    {
        return;
    }
    m_timerUpdateWallet->stop();
    auto netList = m_dataManager->getNetworkList();
    auto appendRequestWallet = [this](const QString& walletName)
    {
        if(!m_requestInfoWalletsName.contains(walletName))
        {
            m_requestInfoWalletsName.append(walletName);
        }
    };

    if(netList.isEmpty() || m_walletsInfo.isEmpty())
    {
        m_timerUpdateWallet->start(1000);
        clearRequestData();
        return;
    }

    auto walletList = getActiveWalletList();

    if(!walletName.isEmpty() && walletList.contains(walletName))
    {
        m_priorityWallet= walletName;
        clearRequestData();
        m_lastRequestInfoNetworkName.append(netList[0]);
        appendRequestWallet(walletName);
    }
    else if((!netList.contains(m_lastRequestInfoNetworkName.last()) ||
              !walletList.contains(m_requestInfoWalletsName.last())) ||
             (m_lastRequestInfoNetworkName.isEmpty() || m_requestInfoWalletsName.isEmpty()))
    {
        m_lastRequestInfoNetworkName.clear();
        m_lastRequestInfoNetworkName.append(netList[0]);
        QString actualWallet;
        if(!m_priorityWallet.isEmpty() && walletList.contains(m_priorityWallet) && !m_requestInfoWalletsName.contains(m_priorityWallet))
        {
            actualWallet = m_priorityWallet;
        }
        else
        {
            actualWallet = walletList.first();
        }
        appendRequestWallet(actualWallet);
    }
    else
    {
        QString network;
        for(const auto& net: netList)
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
            if(m_requestInfoWalletsName.size() == walletList.size())
            {
                clearRequestData();
                m_timerUpdateWallet->start(TIME_WALLET_INFO_UPDATE);
                return;
            }
            else
            {
                for(const auto& wallet: walletList)
                {
                    if(!m_requestInfoWalletsName.contains(wallet))
                    {
                        appendRequestWallet(wallet);
                        m_lastRequestInfoNetworkName.clear();
                        m_lastRequestInfoNetworkName.append(netList[0]);
                        break;
                    }
                }
            }
        }
    }
    QString address = m_walletsInfo.value(m_requestInfoWalletsName.last())
                          .walletInfo.value(m_lastRequestInfoNetworkName.last()).address;
    if(address.isEmpty())
    {
        qDebug() << "[DapWalletsManagerApp] [rcvWalletAddress] Unexpected problem, the address was not received earlier. Requesting it again.";
    }
    else
    {
        requestWalletInfo(m_requestInfoWalletsName.last(), address, m_lastRequestInfoNetworkName.last());
    }
}

void DapWalletsManagerApp::rcvWalletAddress(const QVariant &rcvData)
{
    qDebug()<<"DapWalletsManagerApp::rcvWalletAddress start";
    auto byteArrayData = DapCommonMethods::convertJsonResult(rcvData.toByteArray());
    QJsonDocument document = QJsonDocument::fromJson(byteArrayData);

    if(document.isNull() || document.isEmpty())
    {
        qDebug()<<"DapWalletsManagerApp::rcvWalletAddress stop1";
        return;
    }

    QJsonObject inObject = document.object();
    QString walletName = inObject.value(Dap::KeysParam::WALLET_NAME).toString();
    QJsonArray netArray = inObject.value(Dap::KeysParam::RESULT_ARRAY).toArray();
    if(netArray.isEmpty())
    {
        qWarning() << "[DapWalletsManagerApp][rcvWalletAddress] The wallet addresses were not found. wallet: "<< walletName;
        QJsonDocument replyDoc = QJsonDocument::fromJson(rcvData.toByteArray());
        QJsonObject replyObj = replyDoc.object();
        if(replyObj.contains(Dap::JsonKeys::ERROR_KEY))
        {
            QJsonObject resultObj = replyObj.value(Dap::JsonKeys::ERROR_KEY).toObject();
            if(resultObj.contains(Dap::JsonKeys::STATUS))
            {
                int status = resultObj.value(Dap::JsonKeys::STATUS).toInt();
                if(status == 2)
                {
                    m_walletsInfo.remove(walletName);
                    qWarning() << QString("Wallet %1 was delet from list.").arg(walletName);
                }
            }
        }

        updateAddressWallets();
        qDebug()<<"DapWalletsManagerApp::rcvWalletAddress stop2";
        return;
    }
    bool isUpdated = false;
    for(const auto& itemValue: netArray)
    {
        auto item = itemValue.toObject();
        QString networkName = item.value(Dap::KeysParam::NETWORK_NAME).toString();
        QString address = item.value(Dap::KeysParam::WALLET_ADDRESS).toString();
        if(m_walletsInfo.contains(walletName))
        {
            if(m_walletsInfo.value(walletName).walletInfo.contains(networkName))
            {
                auto& netInfo = m_walletsInfo[walletName].walletInfo[networkName];
                if(netInfo.address.isEmpty())
                {
                    netInfo.address = address;
                    setIsLoad(m_walletsInfo[walletName], true);
                    emit walletInfoChanged(m_walletsInfo.value(walletName), networkName);
                    isUpdated = true;
                }
            }
        }
    }
    if(m_walletsInfo.contains(m_priorityWallet) && m_priorityWallet == walletName && isUpdated)
    {
        updateInfoWallets(m_priorityWallet);
    }

    updateAddressWallets();
}

void DapWalletsManagerApp::rcvWalletInfo(const QVariant &rcvData)
{
    if(m_requestInfoWalletsName.isEmpty() || m_lastRequestInfoNetworkName.isEmpty())
    {
        clearRequestData();
        return;
    }
    if(!m_isRequestInfo)
    {
        return;
    }

    m_timerAlarmUpdateWallet->stop();
    auto byteArrayData = DapCommonMethods::convertJsonResult(rcvData.toByteArray());
    QJsonDocument document = QJsonDocument::fromJson(byteArrayData);

    if(document.isNull() || document.isEmpty())
    {
        return;
    }

    QJsonObject inObject = document.object();

    QString walletAddr = inObject.value(Dap::JsonKeys::WALLET_ADDRESS).toString();
    QString networkName = inObject.value(Dap::JsonKeys::NETWORK_NAME).toString();  

    if(walletAddr.isEmpty())
    {
        qWarning() << "[DapWalletsManagerApp] Empty wallet address for " << networkName << " network";
        return;
    }

    QString walletName = inObject.value(Dap::JsonKeys::WALLET_NAME).toString();
    if(walletAddr.isEmpty())
    {
        qWarning() << "[DapWalletsManagerApp] Empty wallet name for " << networkName << " network";
        return;
    }

    if(walletName != m_requestInfoWalletsName.last() || m_lastRequestInfoNetworkName.last() != networkName)
    {
        return;
    }
    m_isRequestInfo = false;
    QJsonObject netObject = inObject.value(Dap::JsonKeys::NETWORK).toObject();
    QString netWalletAddress = netObject.value(Dap::JsonKeys::ADDRESS).toString();

    QJsonArray tokens = netObject.value(Dap::JsonKeys::TOKENS).toArray();
    CommonWallet::WalletNetworkInfo netInfo;
    netInfo.network = networkName;
    netInfo.address = netWalletAddress;
    for(const auto& value: std::as_const(tokens))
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

    if(walletName.isEmpty())
    {
        qWarning() << "[DapWalletsManagerApp] The list does not contain a wallet with the name " << walletName;
        return;
    }

    auto& wallet = m_walletsInfo[walletName];
    if(!wallet.walletInfo.contains(networkName))
    {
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
            wallet.walletInfo.insert(networkName, netInfo);
            isUpdateNetwork = true;
        }

        setIsLoad(wallet, true);

        if(isUpdateNetwork)
        {
            emit walletInfoChanged(m_walletsInfo.value(walletName), networkName);
        }
    }
    updateInfoWallets();
}

void DapWalletsManagerApp::alarmTimerSlot()
{
    if(!m_requestInfoWalletsName.isEmpty() || !m_requestInfoWalletsName.isEmpty())
    {
        qDebug() << QString("[DapWalletsManagerApp] ALARM The waiting time for requesting information about wallet %1 of network %2 has been exceeded.")
                        .arg(m_requestInfoWalletsName.last(), m_lastRequestInfoNetworkName.last());
    }
    else
    {
        qDebug() << QString("[DapWalletsManagerApp] ALARM The waiting time for requesting information about wallet.");
    }
    if(!m_isRequestInfo)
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

    for(auto& wallet: m_walletsInfo)
    {
        bool isUpdate = false;
        auto currentNets = wallet.walletInfo.keys();
        if(wallet.status == Dap::WalletStatus::NON_ACTIVE_KEY || DapCommonMethods::isEqualStringList(currentNets, netList))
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
        if(isUpdate)
        {
            emit walletInfoChanged(wallet);
        }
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
    m_requestInfoWalletsName.clear();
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
    QStringList pathList;
    Q_ASSERT_X(!m_priorityPath.isEmpty(), "DapWalletsManagerApp", "No wallet path");
    pathList.append(m_priorityPath);
    pathList.append(m_migratePath);
    pathList.append(m_otherPaths);

    QVariantMap request = {{Dap::KeysParam::PATH_LIST, std::move(pathList)}
                           ,{Dap::KeysParam::NODE_MODE_KEY, Dap::NodeMode::REMOTE_MODE}};

    DapTaskRunner::run("DapGetListWalletsAppCommand", request, this, &DapWalletsManagerApp::walletsListReceived);
}

void DapWalletsManagerApp::requestWalletInfo(const QString& walletName, const QString& walletAddr, const QString& network)
{
    m_isRequestInfo = true;
    QString nodeMode = DapNodeMode::getNodeMode() == DapNodeMode::NodeMode::LOCAL ? Dap::NodeMode::LOCAL_MODE : Dap::NodeMode::REMOTE_MODE;
    QVariantMap request = {{Dap::KeysParam::WALLET_NAME, m_requestInfoWalletsName.last()}
                          ,{Dap::KeysParam::WALLET_ADDRESS, walletAddr}
                          ,{Dap::KeysParam::NETWORK_NAME, network}
                          ,{Dap::KeysParam::NODE_URL, m_dataManager->getUrlNode()}
                          ,{Dap::KeysParam::NODE_MODE_KEY, nodeMode}};

    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    DapTaskRunner::run("DapGetWalletInfoCommand", request, this, &DapWalletsManagerApp::rcvWalletInfo, controller ? controller : nullptr);

    m_timerAlarmUpdateWallet->start(TIME_ALARM_REQUEST);
}

void DapWalletsManagerApp::requestWalletAddress(const QString& walletName, const QString& path, const QStringList& netList)
{
    QVariantMap request = {{Dap::KeysParam::NETWORK_LIST, netList}
                             ,{Dap::KeysParam::WALLET_PATH, path}
                             ,{Dap::KeysParam::WALLET_NAME, walletName}};


    DapTaskRunner::run("DapGetWalletAddressCommand", request, this, &DapWalletsManagerApp::rcvWalletAddress);
}

void DapWalletsManagerApp::clearAndUpdateDataSlot()
{
    m_walletsInfo.clear();
    m_walletsListTimer->stop();
    m_timerUpdateWallet->stop();
    m_timerAlarmUpdateWallet->stop();
    m_walletListCash.clear();
    m_requestInfoWalletsName.clear();
    m_lastRequestInfoNetworkName.clear();
    m_isRequestInfo = false;

    updateListWallets();
    m_walletsListTimer->start(TIME_WALLET_LIST_UPDATE);
}
