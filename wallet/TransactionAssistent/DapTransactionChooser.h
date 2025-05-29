#pragma once

#include <QObject>
#include "DataManager/WalletInfo.h"
#include "handlers/Factory/DapTaskRunner.h"


class DapTransactionChooser : public QObject
{
public:
    DapTransactionChooser();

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
        DapTaskRunner::run(transactionsName, requestMod, receiver, method);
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
        DapTaskRunner::run(transactionsName, requestMod, callback);
    }
protected:
    static QString getTransactionNameAndUpdateParams(const QString& nodeTx, const QString& appTx, QVariantMap &request, const CommonWallet::WalletInfo &walletInfo);
};
