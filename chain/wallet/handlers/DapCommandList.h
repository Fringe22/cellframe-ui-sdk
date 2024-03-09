#ifndef DAPCOMMANDLIST_H
#define DAPCOMMANDLIST_H
#include <QString>
#include <QDebug>
#include <QProcess>
#include <QObject>
#include <QMap>

namespace DapWalletSpace
{
    struct BalanceType
    {
        QString coins = "";
        QString datoshi = "";
        QString token = "";
    };

    struct WalletInfoType
    {
        QString walletName = "";
        QString address = "";
        QString networkName = "";
        QList<BalanceType> tokenList;
    };
}

namespace NetworkSpace
{
    struct NetworkStatus
    {
        QString network = "";
        QString currentAddress = "";
        QString activeLinks = "";
        QString totalLinks = "";
        QString currantState = "";
        QString targetState = "";
    };

    struct ValidatorItem
    {
        QString coin = "";
        QString datoshi = "";
    };

    struct FeeInfoStruct
    {
        QString netCoins = "";
        QString netDatoshi = "";
        QString netTicker = "";
        QString netAddr = "";
        QString valTicker = "";
        QMap<QString, ValidatorItem> validatorFeeList;
    };
}


class DapCommandList:public QObject
{
public:
    DapCommandList(QObject *parent=nullptr);

    QStringList getListNetworks();
    QString addWallet(const QVariant &args);
    QString createPassForWallet(const QVariant &args);
    QString getFeeComand(const QString &net);
    NetworkSpace::FeeInfoStruct getFee(const QString &net);
    QString getListOrders(const QString &net);
    QString getListTokens(const QString &net);
    QString getRequestListWallets();
    QMap<QString, QString> getListWallets();
    QString getNetworkStateCommand(const QString &net);
    NetworkSpace::NetworkStatus getNetworkState(const QString &net);
    QString getWalletInfoCommand(const QString &net, const QString &wallet);
    DapWalletSpace::WalletInfoType getWalletInfo(const QString &net, const QString &wallet);
    QString getTXHistory(const QString &net, const QString &wallet);
    QString createTransaction(const QVariant &args);
    QString getXchangeOrdersList(const QString &net);
    QString getXchangeTokenPairsList(const QString &net);
    QString getXchangeAverage(const QVariant &args);
    QString getXchangeHistory(const QVariant &args);
    QString getXchangeList(const QVariant &args);
    QString mempoolProcess(const QVariant &args);
    QString networkGoTo(const QVariant &args);
    QString networkSingleSync(const QString &net);
    QString removeChainsOrGdb(const QVariant &args);
    QString runCmd(const QVariant &args);
    QString tokenDecl(const QVariant &args);
    QString tokenEmission(const QVariant &args);
    QString getVersion();
    QString walletActivateOrDeactivate(const QVariant &args);
    QString xchangeOrderCreate(const QVariant &args);
    QString xchangeOrderPurchase(const QVariant &args);
    QString xchangeOrderRemove(const QVariant &args);
    QString getListMempool(const QString &net);
    QString getWalletAddress(const QString &net, const QString &wallet);
    QString createVPNOrder(const QVariant &args);
    QString createStakeOrder(const QVariant &args);
    QString getListChains();

    void restartNode();

private:
    QString requestToNode(QString cmd);
};

#endif // DAPCOMMANDLIST_H
