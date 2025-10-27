#include "DapTransactionProcessor.h"
#include "DapCoin.h"
#include "Transactions/DapTransactionBaseCommand.h"

#define DEBUG qDebug() << "[DapTransactionProcessor] "
#define WARNING qWarning() << "[DapTransactionProcessor] "

DapTransactionProcessor::DapTransactionProcessor(QObject* parent)
    : QObject(parent)
    , m_isProcessing(false)
{
}

DapTransactionProcessor::~DapTransactionProcessor()
{
}

QVariant DapTransactionProcessor::getErrorTransaction(const QVariantMap& paramsMap, const QString &error, int errorNumber)
{
    QJsonObject resultObject;
    DapAbstractCommand::addWeb3Result(resultObject, paramsMap);
    resultObject.insert(Dap::JsonKeys::ERROR_KEY, error);
    QJsonObject infoObject;
    infoObject.insert(Dap::JsonKeys::SUCCESS, false);
    infoObject.insert("message", error);
    infoObject.insert(Dap::JsonKeys::NUMBER_ERROR, errorNumber);
    infoObject.insert(Dap::KeysParam::WALLET_ADDRESS, paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString());
    DapTransactionBaseCommand::resultObjectUpdate(infoObject, paramsMap);

    resultObject.insert(Dap::JsonKeys::RESULT_KEY, infoObject);
    DEBUG << "The transaction has not been sent!";
    DEBUG << "message: " << error;

    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

bool DapTransactionProcessor::updateTransactionData(DapDataManager *dataManager)
{
    Q_ASSERT_X(dataManager, "DapTransactionProcessor", "Data manager not found");
    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    if(walletName.isEmpty())
    {
        QString error = QString("Wallet name is empty");
        QVariant rcvData = getErrorTransaction(m_currentParams, error, 2);
        finishProcess(rcvData);
        return false;
    }

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty())
    {
        QString error = QString("Network is empty");
        QVariant rcvData = getErrorTransaction(m_currentParams, error, 3);
        finishProcess(rcvData);
        return false;
    }

    {
        auto networkManager = dataManager->getNetworkManager();
        Q_ASSERT_X(networkManager, "DapTransactionProcessor", "Network manager not found");

        QStringList netList = networkManager->getNetworkList();
        if(!netList.contains(network))
        {
            QString error = QString("Network %1 not found").arg(network);
            QVariant rcvData = getErrorTransaction(m_currentParams, error, 4);
            finishProcess(rcvData);
            return false;
        }
    }

    {
        auto walletManager = dataManager->getWalletManager();
        Q_ASSERT_X(walletManager, "DapTransactionProcessor", "Wallet manager not found");

        auto walletsList = walletManager->getWalletsInfo().keys();

        if(!walletsList.contains(walletName))
        {
            QString error = QString("Wallet %1 not found").arg(walletName);
            QVariant rcvData = getErrorTransaction(m_currentParams, error, 5);
            finishProcess(rcvData);
            return false;
        }
        auto walletInfo = walletManager->getWalletInfo(walletName);

        if(!m_currentParams.contains(Dap::KeysParam::WALLET_ADDRESS))
        {
            QString walletAddress = walletInfo.walletInfo.value(network).address;
            if(walletAddress.isEmpty())
            {
                QString error = "Wallet address not found";
                QVariant rcvData = getErrorTransaction(m_currentParams, error, 6);
                finishProcess(rcvData);
                return false;
            }
            m_currentParams.insert(Dap::KeysParam::WALLET_ADDRESS, std::move(walletAddress));
        }
        
        // Fallback: Set isNeedSign if not already set (protection against architectural changes)
        if(!m_currentParams.contains(Dap::KeysParam::NEED_SIGN_KEY))
        {
            bool isNodeWallet = walletInfo.isNodeWallet;
            m_currentParams.insert(Dap::KeysParam::NEED_SIGN_KEY, !isNodeWallet);
            DEBUG << "Setting isNeedSign=" << (!isNodeWallet) << " (fallback for wallet type)";
        }
    }
    {
        auto feeManager = dataManager->getFeeManager();
        Q_ASSERT_X(feeManager, "DapTransactionProcessor", "Fee manager not found");
        auto feeInfo = feeManager->getFee(network);
        if(!m_currentParams.contains(Dap::KeysParam::FEE))
        {
            QString fee = feeInfo.validatorFee.value(Dap::FeeKeys::MEDIAN_FEE_DATOSHI);
            if(fee.isEmpty())
            {
                QString error = "Fee not found";
                QVariant rcvData = getErrorTransaction(m_currentParams, error, 7);
                finishProcess(rcvData);
                return false;
            }
            if(fee == "0" || fee == "0.0")
            {
                fee = Dap::Coin("0.05").toDatoshiString();
            }
            m_currentParams.insert(Dap::KeysParam::FEE, std::move(fee));
        }
        else
        {
            QString fee = m_currentParams.value(Dap::KeysParam::FEE).toString();
            Dap::Coin coin(fee);
            m_currentParams.insert(Dap::KeysParam::FEE, std::move(coin.toDatoshiString()));
        }
        m_currentParams.insert(Dap::KeysParam::FEE_NET,         feeInfo.netFee.value(Dap::FeeKeys::FEE_DATOSHI));
        m_currentParams.insert(Dap::KeysParam::FEE_NET_ADDR,    feeInfo.netFee.value(Dap::FeeKeys::FEE_ADDR));
        m_currentParams.insert(Dap::KeysParam::TOKEN_NATIVE,    feeInfo.validatorFee.value(Dap::FeeKeys::FEE_TICKER));
    }
    return true;
}

bool DapTransactionProcessor::validateTsdUsage(DapDataManager* dataManager, DapTransactionProcessor* processor)
{
    Q_ASSERT_X(dataManager, "DapTransactionProcessor", "Data manager not found");
    Q_ASSERT_X(processor, "DapTransactionProcessor", "Processor not found");

    auto walletManager = dataManager->getWalletManager();
    Q_ASSERT_X(walletManager, "DapTransactionProcessor", "Wallet manager not found");

    QString walletName = processor->m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    CommonWallet::WalletInfo walletInfo = walletManager->getWalletInfo(walletName);
    bool isNode = walletInfo.isNodeWallet;

    const QString nodeTx = processor->m_currentNodeTx;
    const QString appTx = processor->m_currentAppTx;

    if(processor->m_currentParams.contains(Dap::KeysParam::TSD_ARRAY))
    {
        if(isNode && nodeTx != "DapCreateJsonTransactionCommand")
        {
            QString error = QString("The wallet belongs to node. %1 does not support tsd data yet").arg(nodeTx);
            QVariant rcvData = getErrorTransaction(processor->m_currentParams, error, 8);
            processor->finishProcess(rcvData);
            return false;
        }
    }

    return true;
}

void DapTransactionProcessor::processTransaction(const QString& nodeTx,
                                               const QString& appTx,
                                               const QVariantMap& params,
                                               TransactionCallback callback,
                                               bool isNoQueue)
{
    // Store current transaction info
    m_currentNodeTx = nodeTx;
    m_currentAppTx = appTx;
    m_currentParams = params;
    m_currentCallback = callback;
    m_isProcessing = true;
    m_isNoQueue = isNoQueue;
}

QString DapTransactionProcessor::getWalletName()
{
    return m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
}

void DapTransactionProcessor::handleUserConfirmation(bool approved)
{
    if (!approved)
    {
        if(m_currentCallback)
        {
            // user no approved
            QVariant rcvData = getErrorTransaction(m_currentParams, QString("The user refused to create a transaction."), 1);
            finishProcess(rcvData);
        }
        return;
    }
    auto callback = [this](const QVariant& rcvData)
    {
        finishProcess(rcvData);
    };
    /// If you need to use a transaction queue, then use DapQueueTransactionChooser if you need to send a transaction immediately, then DapTransactionChooser
    if(!m_isNoQueue)
    {
        DapQueueTransactionChooser::sendTx(m_currentNodeTx, m_currentAppTx, m_currentParams, m_walletInfo, callback);
    }
    else
    {
        DapTransactionChooser::sendTx(m_currentNodeTx, m_currentAppTx, m_currentParams, m_walletInfo, callback);
    }

}

QJsonObject DapTransactionProcessor::getBodyObject(const QString &name, const QString &info, const QString &add, bool isCopy)
{
    QJsonObject result;
    if(!name.isEmpty())
    {
        result.insert(NAME_ITEM_KEY, name);
    }
    if(!info.isEmpty())
    {
        result.insert(INFO_ITEM_KEY, info);
    }
    if(!add.isEmpty())
    {
        result.insert(ADDITIONAL_ITEM_KEY, add);
    }
    result.insert(COPY_BUTTON_KEY, isCopy);

    return result;
}

QJsonObject DapTransactionProcessor::getBodyObject(const QString &name, const QStringList &info, const QString &add, bool isCopy)
{
    QJsonObject result;
    if(!name.isEmpty())
    {
        result.insert(NAME_ITEM_KEY, name);
    }
    if(!info.isEmpty())
    {
        QJsonArray infoArray;
        for (const auto& item : info) infoArray.append(item);
        result.insert(INFO_ITEM_KEY, infoArray);
    }
    if(!add.isEmpty())
    {
        result.insert(ADDITIONAL_ITEM_KEY, add);
    }
    result.insert(COPY_BUTTON_KEY, isCopy);

    return result;
}

void DapTransactionProcessor::finishProcess(const QVariant &rcvData)
{
    if(m_currentCallback)
    {
        m_currentCallback(rcvData);
    }
    emit finished();
}

