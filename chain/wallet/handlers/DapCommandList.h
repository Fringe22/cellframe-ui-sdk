#ifndef DAPCOMMANDLIST_H
#define DAPCOMMANDLIST_H
#include <QString>
#include <QVariant>
#include <memory>
#include "dapconfigreader.h"
#include "CommandType.h"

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
    QVariant addWallet(const QVariant &args);
    QVariant createPassForWallet(const QVariant &args);
    QVariant getFee(const QString &net);
    QVariant getListOrders(const QString &net);
    QVariant getListTokens(const QString &net);
    QVariant getRequestListWallets();
    QStringList getListWallets();
    QVariant getNetworkState(const QString &net);
    QVariant getWalletInfo(const QString &net, const QString &wallet);
    QVariant getTXHistory(const QString &net, const QString &wallet);
    QVariant createTransaction(const QVariant &args);
    QVariant getXchangeOrdersList(const QString &net);
    QVariant getXchangeTokenPairsList(const QString &net);
    QVariant getXchangeAverage(const QVariant &args);
    QVariant getXchangeHistory(const QVariant &args);
    QVariant getXchangeList(const QVariant &args);
    QVariant mempoolProcess(const QVariant &args);
    QVariant networkGoTo(const QVariant &args);
    QVariant networkSingleSync(const QString &net);
    QVariant removeChainsOrGdb(const QVariant &args);
    QVariant runCmd(const QVariant &args);
    QVariant tokenDecl(const QVariant &args);
    QVariant tokenEmission(const QVariant &args);
    QVariant getVersion();
    QVariant walletActivateOrDeactivate(const QVariant &args);
    QVariant xchangeOrderCreate(const QVariant &args);
    QVariant xchangeOrderPurchase(const QVariant &args);
    QVariant xchangeOrderRemove(const QVariant &args);
    QVariant getListMempool(const QString &net, const QString &wallet);
    QVariant getMempoolHashInfo(const QVariant &args);

    Command::NetCommissionInfo getNetCommissionInfo(const QString& net);
    void restartNode();

private:

    // Singletons should not be cloneable and assignable
    DapCommandList(const DapCommandList&) = delete;
    DapCommandList& operator=(const DapCommandList&) = delete;

    QString socketPath;
    uint16_t socketPort;

    QVariant requestToNodeJSON(QString cmd);
    QVariant requestToNode(QString cmd);
};

#endif // DAPCOMMANDLIST_H
