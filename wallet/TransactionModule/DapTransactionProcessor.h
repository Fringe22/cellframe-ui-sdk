#pragma once

#include <QObject>
#include <QString>
#include <QVariantMap>
#include <QPointer>
#include <functional>
#include "IOperationProcessor.h"
#include "DapQueueTransactionChooser.h"
#include "DapDataManager.h"
#include "handlers/DapAbstractCommand.h"
#include "handlers/Core/IExecutionSession.h"

/**
 * @brief Base class for transaction processors
 * 
 * Implements IOperationProcessor interface for integration with
 * DapOperationUIManager. All transaction-specific processors
 * should inherit from this class.
 */
class DapTransactionProcessor : public QObject, public IOperationProcessor
{
    Q_OBJECT
public:
    enum class ProcessingType
    {
        DIRECT,      // Process transaction directly using DapTaskRunner
        QUEUED       // Process transaction through queue using DapQueueTransactionChooser
    };

    using TransactionCallback = std::function<void(const QVariant&)>;
    using SendDataCallback = std::function<void(const QVariantMap&)>;

    explicit DapTransactionProcessor(QObject* parent = nullptr);
    virtual ~DapTransactionProcessor();

    static QVariant getErrorTransaction(const QVariantMap &paramsMap, const QString& error, int errorNumber = 0,
                                         const OperationContext& ctx = {});
    virtual bool updateTransactionData(DapDataManager* dataManager);
    static bool validateTsdUsage(DapDataManager* dataManager, DapTransactionProcessor* processor);

    // Process transaction with given commands and parameters
    virtual void processTransaction(const QString& commandTx,
                                    const QVariantMap& params,
                                    TransactionCallback callback = nullptr, bool isNoQueue = false);

    // Process transaction with class method
    template<typename T>
    void processTransaction(const QString& commandTx,
                          const QVariantMap& params,
                          T* receiver,
                          void (T::*method)(const QVariant&))
    {
        auto callback = [receiver, method](const QVariant& result) {
            if (receiver)
                (receiver->*method)(result);
        };
        processTransaction(commandTx, params, callback);
    }

    virtual QVariantMap formatTransactionInfo() = 0;

    QString getWalletName();
    void setWalletInfo(const CommonWallet::WalletInfo &walletInfo) {m_walletInfo = walletInfo;}
    
    /// Set execution session context (also updates opContext.sessionId)
    void setSession(CommandExecution::IExecutionSession* session) { 
        m_session = session;
        if (session) {
            m_opContext.sessionId = session->sessionId();
        }
    }
    
    /// Get enriched params for command execution (userParams + opContext merged)
    QVariantMap enrichedParams() const;
    
    // ==================== IOperationProcessor Implementation ====================
    
    QString commandName() const override { return m_commandTx; }
    QVariantMap userParams() const override { return m_userParams; }
    CommandExecution::IExecutionSession* session() const override { return m_session; }
    QVariantMap formatOperationInfo() override { return formatTransactionInfo(); }
    OperationType operationType() const override { return OperationType::Write; }
    QObject* asQObject() override { return this; }
    
    /// Set operation context
    void setOperationContext(const OperationContext& ctx) { m_opContext = ctx; }
    
    /// Get operation context
    const OperationContext& operationContext() const { return m_opContext; }
    
public slots:
    void handleUserConfirmation(bool approved) override;

signals:
    void finished();

public:
    /// Finish processing and invoke callback
    void finishProcess(const QVariant& rcvData);

protected:   
    QJsonObject getBodyObject(const QString& name, const QString& info, const QString& add = "", bool isCopy = false);
    QJsonObject getBodyObject(const QString& name, const QStringList& info, const QString& add = "", bool isCopy = false);
protected:
    QString m_commandTx;
    QVariantMap m_userParams;       ///< Original user parameters (immutable)
    QVariantMap m_currentParams;    ///< Working params (userParams + enrichment)
    CommonWallet::WalletInfo m_walletInfo;
    TransactionCallback m_currentCallback = nullptr;
    bool m_isNoQueue = false;
    bool m_isProcessing;

    const QString WALLET_NAME_TEXT = tr("Wallet name:");
    const QString WALLET_ADDRESS_TEXT = tr("Wallet addr.:");
    const QString AMOUNT_TEXT = tr("Amount:");
    const QString SEND_TO_TEXT = tr("Send to:");
    const QString NETWORK_TEXT = tr("Network:");
    const QString FEE_VARIDATOR_TEXT = tr("Validator fee:");
    const QString FEE_NET_TEXT = tr("Network fee:");
    // const QString FEE_NETWORK_ADDRESS_TEXT = tr("Network addr:");
    const QString CERT_NAME_TEXT = tr("Certificate:");
    const QString PUB_KEY_TEXT = tr("Public key:");
    const QString PAIR_TEXT = tr("Pair:");
    const QString RATE_TEXT = tr("Rate:");
    const QString HASH_TEXT = tr("Hash:");
    const QString RECEIVE_TEXT = tr("You will receive:");

    const QString HEAD_KEY = "head";
    const QString BODY_KEY = "body";
    const QString NAME_ITEM_KEY = "name";
    const QString INFO_ITEM_KEY = "info";
    const QString ADDITIONAL_ITEM_KEY = "additionalInfo";
    const QString COPY_BUTTON_KEY = "copyButton";
    
    /// Execution session context
    CommandExecution::IExecutionSession* m_session = nullptr;
    
    /// Operation context - internal wallet data
    OperationContext m_opContext;
}; 
