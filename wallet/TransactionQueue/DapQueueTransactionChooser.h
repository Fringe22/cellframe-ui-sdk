#pragma once

#include "handlers/Factory/DapTaskRunner.h"
#include "TransactionAssistent/DapTransactionChooser.h"
#include "TransactionQueue/DapTransactionQueueController.h"

class DapQueueTransactionChooser : public DapTransactionChooser
{
public:
    DapQueueTransactionChooser();

    template <typename T>
    static void sendTx(const QString& nodeTx, const QString& appTx, const QVariantMap &request, const CommonWallet::WalletInfo &walletInfo,
                       T* receiver, void (T::*method)(const QVariant&))
    {
        QVariantMap requestMod = request;
        QString transactionsName = getTransactionNameAndUpdateParams(nodeTx, appTx, requestMod, walletInfo);
        if(transactionsName.isEmpty())
        {
            return;
        }
        QVariant respond;
        if(toQueueManager(transactionsName, requestMod, respond))
        {
            QPointer<T> safeReceiver(receiver);

            auto callback = [safeReceiver, method](const QVariant& result)
            {
                DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
                Q_ASSERT_X(controller, "DapTransactionQueueController", "Not found");
                controller->createTransactionRespond(result);
                if(safeReceiver)
                {
                    (safeReceiver->*method)(result);
                }
                else
                {
                    qDebug() << "Receiver was already deleted before callback.";
                }
            };
            DapTaskRunner::run(transactionsName, requestMod, std::move(callback));
        }
        else
        {
            QPointer<T> safeReceiver(receiver);
            if(safeReceiver)
            {
                (safeReceiver->*method)(respond);
            }
            else
            {
                qDebug() << "Receiver was already deleted before callback.";
            }
        }
    }

    static void sendTx(const QString& nodeTx, const QString& appTx, const QVariantMap &request, const CommonWallet::WalletInfo &walletInfo,
                       std::function<void(const QVariant&)> callback = nullptr)
    {
        QVariantMap requestMod = request;
        QString transactionsName = getTransactionNameAndUpdateParams(nodeTx, appTx, requestMod, walletInfo);
        if(transactionsName.isEmpty())
        {
            return;
        }
        QVariant respond;
        if(toQueueManager(transactionsName, requestMod, respond))
        {
            auto queueCallback = [callback](const QVariant& result)
            {
                DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
                Q_ASSERT_X(controller, "DapTransactionQueueController", "Not found");
                controller->createTransactionRespond(result);
                if(callback)
                {
                    callback(result);
                }
            };

            DapTaskRunner::run(transactionsName, requestMod, std::move(queueCallback));
        }
        else
        {
            if(callback)
            {
                callback(respond);
            }
        }

    }
private:
    static bool toQueueManager(const QString& transactionName, QVariantMap &paramsMap, QVariant &respond);
};
