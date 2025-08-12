#ifndef WALLETINFO_H
#define WALLETINFO_H

#include <QString>
#include <QList>
#include <QMap>

namespace CommonWallet
{
    struct WalletSignInfo
    {
        QString sign = QString();
        bool isDeprecated = false;
    };
    struct WalletTokensInfo
    {
        bool isLoad = false;
        QString tokenName = QString();
        QString value = QString();
        QString datoshi = QString();
        QString ticker = QString();
        QString network = QString();
        QString availableDatoshi = QString();
        QString availableCoins = QString();
    };

    struct WalletNetworkInfo
    {
        QString network = QString();
        QString address = QString();
        bool isLoad = false;
        // tokenName  info
        QList<WalletTokensInfo> networkInfo;
    };

    struct WalletInfo
    {
        QString walletName = QString();
        QString status = QString();
        QString path = QString();
        /// Does the wallet belong to node
        bool isNodeWallet = false;

        bool isMigrate = false;
        bool isLoad = false;
        // networkName info
        QMap<QString, WalletNetworkInfo> walletInfo;
        QMap<QString, WalletSignInfo> walletSignInfo;
    };

    struct FeeInfo
    {
        QMap<QString, QString> netFee;
        QMap<QString, QString> validatorFee;
    };
}

#endif // WALLETINFO_H
