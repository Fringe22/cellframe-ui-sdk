#pragma once

#include <QObject>
#include "DapTransactionProcessor.h"
#include "DapTransactionProcessorFactory.h"
#include "DapTransactionUIManager.h"
#include "DapDataManager.h"

class DapTransactionRunner
{
public:
    // Static run method with class method callback
    template<typename T>
    static void run(
        DapDataManager* dataManager,
        const QStringList& commands,
        const QVariantMap& params,
        T* resultReceiver,
        void (T::*resultMethod)(const QVariant&))
    {
        // Create processor with result callback
        auto processor = DapTransactionProcessorFactory::instance()->createProcessor(
            dataManager, commands, params, resultReceiver, resultMethod);

        if (processor)
        {
            auto transactionsManager = DapTransactionUIManager::instance();
            if(!transactionsManager->isWaitOtherTransaction())
            {
                transactionsManager->setProcessor(processor);
            }
            else
            {
                if (resultReceiver)
                {
                    QVariant result = DapTransactionProcessor::getErrorTransaction(params, QString("Confirmation of another transaction is pending."));
                    (resultReceiver->*resultMethod)(result);
                }
            }
        }
        else
        {
            if (resultReceiver)
            {
                QVariant result = DapTransactionProcessor::getErrorTransaction(params, QString("Error: command not found"));
                (resultReceiver->*resultMethod)(result);
            }
        }
    }

    // Static run method with callback
    static void run(
        DapDataManager* dataManager,
        const QStringList& commands,
        const QVariantMap& params,
        std::function<void(const QVariant&)> resultCallback)
    {
        // Create processor with result callback
        auto processor = DapTransactionProcessorFactory::instance()->createProcessor(
            dataManager, commands, params, resultCallback);

        if (processor)
        {
            auto transactionsManager = DapTransactionUIManager::instance();
            if(!transactionsManager->isWaitOtherTransaction())
            {
                transactionsManager->setProcessor(processor);
            }
            else
            {
                if (resultCallback)
                {
                    QVariant result = DapTransactionProcessor::getErrorTransaction(params, QString("Confirmation of another transaction is pending."));
                    resultCallback(result);
                }
            }
        }
        else
        {
            if (resultCallback)
            {
                QVariant result = DapTransactionProcessor::getErrorTransaction(params, QString("Error: command not found"));
                resultCallback(result);
            }
        }
    }
}; 
