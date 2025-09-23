#include "DapTransactionUIManager.h"
#include "DapTransactionProcessor.h"

DapTransactionUIManager* DapTransactionUIManager::m_instance = nullptr;

DapTransactionUIManager::DapTransactionUIManager(QObject* parent)
    : QObject(parent)
{
}

void DapTransactionUIManager::setWalletInfo()
{
    if(m_transactionProcessor && m_dataManager)
    {
        QString walletName = m_transactionProcessor->getWalletName();
        auto walletInfo = m_dataManager->getWalletManager()->getWalletInfo(walletName);
        m_transactionProcessor->setWalletInfo(std::move(walletInfo));
    }
}

DapTransactionUIManager::~DapTransactionUIManager()
{
    if (m_instance == this)
    {
        m_instance = nullptr;
    }

    if (m_transactionProcessor)
    {
        m_transactionProcessor->deleteLater();
        m_transactionProcessor = nullptr;
    }
}

DapTransactionUIManager* DapTransactionUIManager::instance()
{
    if (!m_instance)
    {
        m_instance = new DapTransactionUIManager();
    }
    return m_instance;
}

void DapTransactionUIManager::setProcessor(DapTransactionProcessor *processor)
{
    if(!m_transactionProcessor)
    {
        if(processor->validateTsdUsage(m_dataManager, processor) && processor->updateTransactionData(m_dataManager))
        {
            m_transactionProcessor = std::move(processor);
            connect(m_transactionProcessor, &DapTransactionProcessor::finished, this, &DapTransactionUIManager::processFinished);
            setWalletInfo();
            sendDataToUI();
        }
    }
}

void DapTransactionUIManager::setDataManger(DapDataManager *dataManager)
{
    m_dataManager = dataManager;
}

void DapTransactionUIManager::sendDataToUI()
{
    QVariantMap data = m_transactionProcessor->formatTransactionInfo();
    emit sendTransactionData(data);
}

void DapTransactionUIManager::processFinished()
{
    m_transactionProcessor.clear();
    m_transactionProcessor = nullptr;
}

void DapTransactionUIManager::userTransactionApproved(bool approved)
{
    if(m_transactionProcessor)
    {
        m_transactionProcessor->handleUserConfirmation(approved);
    }
}
