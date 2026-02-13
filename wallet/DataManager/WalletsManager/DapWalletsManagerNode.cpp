#include "DapWalletsManagerNode.h"
#include "DapServiceControllerBase.h"
#include "DapDataManager.h"
#include <QMap>
#include "DapTransactionQueueController.h"
#include "Factory/DapTaskRunner.h"
#include "DapWalletInterface.h"
#include "NodeGlobals.h"

DapWalletsManagerNode::DapWalletsManagerNode(DapDataManager *dataManager)
    : DapWalletsManagerBase(dataManager), m_walletsListTimer(new QTimer()), m_timerFeeUpdateWallet(new QTimer())
{
    connect(m_walletsListTimer, &QTimer::timeout, this, &DapWalletsManagerNode::updateListWallets, Qt::QueuedConnection);
    connect(m_timerUpdateWallet, &QTimer::timeout, this, &DapWalletsManagerNode::updateCurrentWallet);
}

void DapWalletsManagerNode::initManager()
{
    updateListWallets();
    m_walletsListTimer->start(TIME_WALLET_LIST_UPDATE);
}

void DapWalletsManagerNode::clearRequestData()
{
    m_lastRequestInfoNetworkName.clear();
    m_isRequestInfo = false;
    m_requestInfoWalletsName.clear();
}

void DapWalletsManagerNode::netListChangedSlot()
{
    DapWalletsManagerBase::netListChangedSlot();
    if (!m_isRequestInfo)
    {
        clearRequestData();
    }
    updateInfoWallets();
}

void DapWalletsManagerNode::walletsListReceived(const QVariant &rcvData)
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
    QStringList newListWallet;

    bool isUpdateWallet = false;

    for (const QJsonValue &value : walletArray)
    {
        QJsonObject tmpObject = value.toObject();
        if (tmpObject.contains(Dap::JsonKeys::NAME) && tmpObject.contains(Dap::JsonKeys::STATUS))
        {
            QString walletName = tmpObject[Dap::JsonKeys::NAME].toString();
            newListWallet.append(walletName);
            if (walletName.isEmpty())
            {
                continue;
            }

            if (m_walletsInfo.contains(walletName))
            {
                if (m_walletsInfo[walletName].status != tmpObject[Dap::JsonKeys::STATUS].toString())
                {
                    m_walletsInfo[walletName].status = tmpObject[Dap::JsonKeys::STATUS].toString();
                    emit walletInfoChanged(m_walletsInfo.value(walletName));
                    emit walletStatusChanged(walletName);
                    // sendWalletListChanged();
                }
            }
            else
            {
                CommonWallet::WalletInfo tmpWallet;
                tmpWallet.walletName = walletName;
                tmpWallet.isNodeWallet = true;
                tmpWallet.status = tmpObject[Dap::JsonKeys::STATUS].toString();
                tmpWallet.walletSign = tmpObject.value(Dap::JsonKeys::SIGNS).toString();
                tmpWallet.isSignDeprecated = tmpObject.value(Dap::JsonKeys::SIGN_DEPRICATED).toBool();
                // TODO: Extract publicKeyHash from node CLI response when available
                tmpWallet.publicKeyHash = QString(); // Empty for now
                m_walletsInfo.insert(walletName, std::move(tmpWallet));
                isUpdateWallet = true;
            }
        }
    }

    QStringList curListWallet = m_walletsInfo.keys();
    if (!DapCommonMethods::isEqualStringList(newListWallet, curListWallet))
    {
        QStringList toRemoveList = DapCommonMethods::getDifference(curListWallet, newListWallet);
        for (const auto &wallet : toRemoveList)
        {
            m_walletsInfo.remove(wallet);
            isUpdateWallet = true;
        }
    }

    sendIsFirstUpdate();
    if (isUpdateWallet || updateWalletModel())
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
    for (auto &wallet : m_walletsInfo)
    {
        auto currentNets = wallet.walletInfo.keys();
        if (DapCommonMethods::isEqualStringList(currentNets, netList))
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
    }
    return isUpdate;
}

void DapWalletsManagerNode::rcvWalletInfo(const QVariant &rcvData)
{
    rcvWalletInfoBase(rcvData);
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
    QString nodeMode = DapNodeMode::getNodeMode() == DapNodeMode::NodeMode::LOCAL
                           ? Dap::NodeMode::LOCAL_MODE
                           : Dap::NodeMode::REMOTE_MODE;
    QVariantMap request = {{Dap::KeysParam::NODE_MODE_KEY, nodeMode}, {Dap::KeysParam::NODE_URL, m_dataManager->getUrlNode()}};

    DapTaskRunner::run("DapGetListWalletsNodeCommand", request, this, &DapWalletsManagerNode::walletsListReceived);
}

void DapWalletsManagerNode::requestWalletInfo(const QString &walletName, const QString &network)
{
    m_isRequestInfo = true;
    QString nodeMode = DapNodeMode::getNodeMode() == DapNodeMode::NodeMode::LOCAL
                           ? Dap::NodeMode::LOCAL_MODE
                           : Dap::NodeMode::REMOTE_MODE;
    QVariantMap request = {{Dap::KeysParam::NODE_MODE_KEY, nodeMode}, {Dap::KeysParam::NETWORK_NAME, network}, {Dap::KeysParam::WALLET_NAME, walletName}, {Dap::KeysParam::NODE_URL, m_dataManager->getUrlNode()}};
    DapTransactionQueueController *controller = DapTransactionQueueController::getTransactionController();
    DapTaskRunner::run("DapGetWalletInfoQueueCommand", request, this, &DapWalletsManagerNode::rcvWalletInfo, controller ? controller : nullptr);
}
