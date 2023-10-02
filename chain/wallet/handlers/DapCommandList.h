#ifndef DAPCOMMANDLIST_H
#define DAPCOMMANDLIST_H
#include <QString>
#include <QVariant>
#include <memory>
#include "dapconfigreader.h"

class DapCommandList
{
public:

    // singleton pattern
    static DapCommandList* getInstance() {
        static std::shared_ptr<DapCommandList> instance(new DapCommandList);
        return instance.get();
    }

    DapCommandList() {
        DapConfigReader *config = new DapConfigReader();
        socketPath = config->getItemString("conserver","listen_unix_socket_path","");
        socketPort = static_cast<uint16_t>(config->getItemInt("conserver","listen_port_tcp",0));
        delete config;
    }
    ~DapCommandList() {}

    QStringList getListNetworks();
    QString addWallet(const QVariant &args);
    QString createPassForWallet(const QVariant &args);
    QString getFee(const QString &net);
    QString getListOrders(const QString &net);
    QString getListTokens(const QString &net);
    QString getRequestListWallets();
    QStringList getListWallets();
    QString getNetworkState(const QString &net);
    QString getWalletInfo(const QString &net, const QString &wallet);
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
    QString getListMempool(const QString &net, const QString &wallet);
    void restartNode();

private:

    // Singletons should not be cloneable and assignable
    DapCommandList(const DapCommandList&) = delete;
    DapCommandList& operator=(const DapCommandList&) = delete;

    QString socketPath;
    uint16_t socketPort;

    QString requestToNodeJSON(QString cmd);
    QString requestToNode(QString cmd);
};

#endif // DAPCOMMANDLIST_H
