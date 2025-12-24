#include "DapWalletsManagerNode.h"
#include "DapServiceControllerBase.h"
#include "DapDataManager.h"
#include <QMap>
#include "DapTransactionQueueController.h"
#include "Factory/DapTaskRunner.h"
#include "Factory/OperationContextBuilder.h"
#include "DapWalletInterface.h"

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
    const auto& config = nodeConfig();
    
    // Guard: Don't execute if config is not valid (system not ready)
    if (!config.isValid()) {
        qWarning() << "[DapWalletsManagerNode] Cannot update wallets list: nodeConfig is invalid, waiting for system ready";
        return;
    }

    // Only command-specific params - routing info in context
    QVariantMap request = {};

    auto [ctx, session] = CommandExecution::OperationContextBuilder::create("DapGetListWalletsNodeCommand")
        .withSystemSession()
        .withParams(request)
        .withNodeUrl(config.nodeUrl)
        .withNodeMode(config.nodeMode)
        .build();
    QPointer<DapWalletsManagerNode> self = this;
    DapTaskRunner::runWithContext("DapGetListWalletsNodeCommand", request, ctx, session,
        [self](const QVariant& result) { if (self) self->walletsListReceived(result); });
}

void DapWalletsManagerNode::requestWalletInfo(const QString &walletName, const QString &network)
{
    m_isRequestInfo = true;
    const auto& config = nodeConfig();
    
    // Only command-specific params - routing info in context
    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::WALLET_NAME, walletName}
    };
    DapTransactionQueueController *controller = DapTransactionQueueController::getTransactionController();
    
    auto [ctx, session] = CommandExecution::OperationContextBuilder::create("DapGetWalletInfoQueueCommand")
        .withSystemSession()
        .withParams(request)
        .withNodeUrl(config.nodeUrl)
        .withNodeMode(config.nodeMode)
        .build();
    QPointer<DapWalletsManagerNode> self = this;
    DapTaskRunner::runWithContext("DapGetWalletInfoQueueCommand", request, ctx, session,
        [self](const QVariant& result) { if (self) self->rcvWalletInfo(result); },
        controller ? controller : nullptr);
}
