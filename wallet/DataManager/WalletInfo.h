#ifndef WALLETINFO_H
#define WALLETINFO_H

#include <QString>
#include <QList>
#include <QMap>

namespace CommonWallet
{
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
        qint64 lastUpdated = 0; // msecsSinceEpoch of last successful update
        // tokenName  info
        QList<WalletTokensInfo> networkInfo;
    };

    struct WalletInfo
    {
        QString walletName = QString();
        QString status = QString();
        QString path = QString();
        QString publicKeyHash = QString();
        QString walletSign = QString();
        bool isSignDeprecated = false;
        /// Does the wallet belong to node
        bool isNodeWallet = false;

        bool isMigrate = false;
        bool isLoad = false;
        // networkName info
        QMap<QString, WalletNetworkInfo> walletInfo;
    };

    struct FeeInfo
    {
        QMap<QString, QString> netFee;
        QMap<QString, QString> validatorFee;
    };
}

#endif // WALLETINFO_H
