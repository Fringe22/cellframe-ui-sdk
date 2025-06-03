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

void DapTransactionProcessor::updateTransactionData(DapDataManager *dataManager)
{
    Q_ASSERT_X(dataManager, "DapTransactionProcessor", "Data manager not found");
    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    if(walletName.isEmpty())
    {
        WARNING << "Wallet name not found";
        return;
    }

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty())
    {
        WARNING << "network not found";
        return;
    }

    {
        auto walletManager = dataManager->getWalletManager();
        Q_ASSERT_X(walletManager, "DapTransactionProcessor", "Wallet manager not found");

        auto walletInfo = walletManager->getWalletInfo(walletName);

        if(!m_currentParams.contains(Dap::KeysParam::WALLET_ADDRESS))
        {
            QString walletAddress = walletInfo.walletInfo.value(network).address;
            if(walletAddress.isEmpty())
            {
                WARNING << "Wallet address not found";
                return;
            }
            m_currentParams.insert(Dap::KeysParam::WALLET_ADDRESS, std::move(walletAddress));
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
                WARNING << "fee not found";
                return;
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
}

void DapTransactionProcessor::processTransaction(const QString& nodeTx,
                                               const QString& appTx,
                                               const QVariantMap& params,
                                               TransactionCallback callback)
{
    // Store current transaction info
    m_currentNodeTx = nodeTx;
    m_currentAppTx = appTx;
    m_currentParams = params;
    m_currentCallback = callback;
    m_isProcessing = true;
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
            m_currentCallback(rcvData);
            emit finished();
        }
        return;
    }
    auto callback = [this](const QVariant& rcvData)
    {
        if(m_currentCallback)
        {
            m_currentCallback(rcvData);
            emit finished();
        }
    };
    /// If you need to use a transaction queue, then use DapQueueTransactionChooser if you need to send a transaction immediately, then DapTransactionChooser
    DapQueueTransactionChooser::sendTx(m_currentNodeTx, m_currentAppTx, m_currentParams, m_walletInfo, callback);
}

void DapTransactionProcessor::handleTransactionResult(const QVariant& rcvData)
{
    if (!m_isProcessing)
        return;

    m_isProcessing = false;

    // Execute callback if provided
    if (m_currentCallback)
    {
        m_currentCallback(rcvData);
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

