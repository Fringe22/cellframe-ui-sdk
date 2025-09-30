#pragma once

#include <QObject>
#include "DataManager/WalletInfo.h"
#include "handlers/Factory/DapTaskRunner.h"


class DapTransactionChooser : public QObject
{
public:
    DapTransactionChooser();

    template <typename T>
    static void sendTx(const QString& commandTx, const QVariantMap &request, const CommonWallet::WalletInfo &walletInfo,
                       T* receiver, void (T::*method)(const QVariant&))
    {
        QVariantMap requestMod = request;
        bool isUpdate = updateParams(commandTx, requestMod, walletInfo);

        DapTaskRunner::run(commandTx, requestMod, receiver, method);
    }

    static void sendTx(const QString& commandTx, const QVariantMap &request, const CommonWallet::WalletInfo &walletInfo,
                       std::function<void(const QVariant&)> callback = nullptr)
    {
        QVariantMap requestMod = request;
        bool isUpdate = updateParams(commandTx, requestMod, walletInfo);

        DapTaskRunner::run(commandTx, requestMod, callback);
    }
protected:
    static bool updateParams(const QString& commandTx, QVariantMap &request, const CommonWallet::WalletInfo &walletInfo);
};
