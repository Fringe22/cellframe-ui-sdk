#pragma once

#include <QObject>
#include <QString>
#include <QVariantMap>
#include <QPointer>
#include <functional>
#include "DapTransactionChooser.h"
#include "DapQueueTransactionChooser.h"
#include "DapDataManager.h"

class DapTransactionProcessor : public QObject
{
    Q_OBJECT
public:
    enum class ProcessingType
    {
        DIRECT,      // Process transaction directly using DapTransactionChooser
        QUEUED       // Process transaction through queue using DapQueueTransactionChooser
    };

    using TransactionCallback = std::function<void(const QVariant&)>;
    using SendDataCallback = std::function<void(const QVariantMap&)>;

    explicit DapTransactionProcessor(QObject* parent = nullptr);
    virtual ~DapTransactionProcessor();

    static QVariant getErrorTransaction(const QVariantMap &paramsMap, const QString& error);
    virtual void updateTransactionData(DapDataManager* dataManager);

    // Process transaction with given commands and parameters
    virtual void processTransaction(const QString& nodeTx,
                                  const QString& appTx,
                                  const QVariantMap& params,
                                  TransactionCallback callback = nullptr);

    // Process transaction with class method
    template<typename T>
    void processTransaction(const QString& nodeTx,
                          const QString& appTx,
                          const QVariantMap& params,
                          T* receiver,
                          void (T::*method)(const QVariant&))
    {
        auto callback = [receiver, method](const QVariant& result) {
            if (receiver)
                (receiver->*method)(result);
        };
        processTransaction(nodeTx, appTx, params, callback);
    }

    virtual QVariantMap formatTransactionInfo() = 0;

    QString getWalletName();
    void setWalletInfo(const CommonWallet::WalletInfo &walletInfo) {m_walletInfo = walletInfo;}
public slots:
    void handleUserConfirmation(bool approved);

signals:
    void finished();

protected:   
    virtual void handleTransactionResult(const QVariant& rcvData);

    QString m_currentNodeTx;
    QString m_currentAppTx;
    QVariantMap m_currentParams;
    CommonWallet::WalletInfo m_walletInfo;
    TransactionCallback m_currentCallback;
    bool m_isProcessing;
}; 
