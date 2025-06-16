#pragma once

#include "DapTransactionProcessor.h"
#include <QObject>
#include <QVariantMap>

class DapTransactionUIManager : public QObject
{
    Q_OBJECT
public:
    static DapTransactionUIManager* instance();
    ~DapTransactionUIManager();

    void setProcessor(DapTransactionProcessor* processor);
    void setDataManger(DapDataManager* dataManager);

    bool isWaitOtherTransaction() {return m_transactionProcessor; }
public slots:
    void userTransactionApproved(bool approved);
    void sendDataToUI();

signals:
    void sendTransactionData(const QVariantMap& data);

private slots:
    void processFinished();
private:
    explicit DapTransactionUIManager(QObject* parent = nullptr);

    void setWalletInfo();
private:

    static DapTransactionUIManager* m_instance;

    QPointer<DapTransactionProcessor> m_transactionProcessor = nullptr;
    QPointer<DapDataManager> m_dataManager = nullptr;
}; 
