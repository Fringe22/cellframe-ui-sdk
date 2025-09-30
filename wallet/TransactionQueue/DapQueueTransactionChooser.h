#pragma once

#include "handlers/Factory/DapTaskRunner.h"
#include "TransactionAssistent/DapTransactionChooser.h"
#include "DapTransactionQueueController.h"

class DapQueueTransactionChooser : public QObject
{
public:
    DapQueueTransactionChooser();

    template <typename T>
    static void sendTx(const QString& commandTx, const QVariantMap &request, const CommonWallet::WalletInfo &walletInfo,
                       T* receiver, void (T::*method)(const QVariant&))
    {
        QVariantMap requestMod = request;

        QVariant respond;
        updateParams(commandTx, requestMod, walletInfo);
        if(toQueueManager(commandTx, requestMod, respond))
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
            DapTaskRunner::run(commandTx, requestMod, std::move(callback));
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

    static void sendTx(const QString& commandTx, const QVariantMap &request, const CommonWallet::WalletInfo &walletInfo,
                       std::function<void(const QVariant&)> callback = nullptr)
    {
        QVariantMap requestMod = request;
        QVariant respond;
        updateParams(commandTx, requestMod, walletInfo);
        if(toQueueManager(commandTx, requestMod, respond))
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

            DapTaskRunner::run(commandTx, requestMod, std::move(queueCallback));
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
    static bool updateParams(const QString& commandTx, QVariantMap &request, const CommonWallet::WalletInfo &walletInfo);
};
