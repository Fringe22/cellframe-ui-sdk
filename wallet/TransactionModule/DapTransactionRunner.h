#pragma once

#include <QObject>
#include "DapTransactionProcessor.h"
#include "DapTransactionProcessorFactory.h"
#include "DapTransactionUIManager.h"
#include "DapDataManager.h"

// Forward declaration
namespace CommandExecution {
    class IExecutionSession;
}

class DapTransactionRunner
{
public:
    // Static run method without session (for UI calls)
    template<typename T>
    static void run(
        const QString& command,
        const QVariantMap& params,
        T* resultReceiver,
        void (T::*resultMethod)(const QVariant&), bool isNoQueue = false)
    {
        runWithSession(command, params, nullptr, resultReceiver, resultMethod, isNoQueue);
    }

    static void run(
        const QString& command,
        const QVariantMap& params,
        std::function<void(const QVariant&)> resultCallback, bool isNoQueue = false)
    {
        runWithSession(command, params, nullptr, resultCallback, isNoQueue);
    }
    
    // Static run method with session context
    template<typename T>
    static void runWithSession(
        const QString& command,
        const QVariantMap& params,
        CommandExecution::IExecutionSession* session,
        T* resultReceiver,
        void (T::*resultMethod)(const QVariant&), bool isNoQueue = false)
    {
        // Create processor with result callback
        auto processor = DapTransactionProcessorFactory::instance()->createProcessor(
            command, params, resultReceiver, resultMethod, isNoQueue);

        if (processor)
        {
            // Set session on processor
            processor->setSession(session);
            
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

    static void runWithSession(
        const QString& command,
        const QVariantMap& params,
        CommandExecution::IExecutionSession* session,
        std::function<void(const QVariant&)> resultCallback, bool isNoQueue = false)
    {
        // Create processor with result callback
        auto processor = DapTransactionProcessorFactory::instance()->createProcessor(command, params, resultCallback, isNoQueue);

        if (processor)
        {
            // Set session on processor
            processor->setSession(session);
            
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
