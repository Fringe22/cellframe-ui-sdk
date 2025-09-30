#ifndef DAPABSTRACTTRANSACTIONCOMMAND_H
#define DAPABSTRACTTRANSACTIONCOMMAND_H

#include <QObject>
#include <QVariantMap>


#include "DapCoin.h"
#include "DapWalletInterface.h"
#include "dap_chain_net_tx.h"
#include "Transactions/DapTransactionBaseCommand.h"

class DapAbstractTransactionCommand : public DapTransactionBaseCommand
{
    Q_OBJECT
public:

    const QMap<QString, QPair<quint64, const char *>> m_netMap = {
        {"riemann",  {0x000000000000dddd, "tKEL"}},
        {"raiden",   {0x000000000000bbbb, "tCELL"}},
        {"KelVPN",   {0x1807202300000000, "KEL"}},
        {"Backbone", {0x0404202200000000, "CELL"}},
        {"mileena",  {0x000000000000cccc, "tMIL"}},
        {"subzero",  {0x000000000000acca, "tCELL"}}
    };

    const QMap<QString, QPair<dap_chain_id_t, dap_chain_id_t>> m_chainsIdMap = { //net name, zerochain, mainchain
        {"riemann",  {{.uint64 = 0}, {.uint64 = 1}}},
        {"raiden",   {{.uint64 = 0}, {.uint64 = 1}}},
        {"KelVPN",   {{.uint64 = 0}, {.uint64 = 1}}},
        {"Backbone", {{.uint64 = 0}, {.uint64 = 2}}},
        {"mileena",  {{.uint64 = 0}, {.uint64 = 1}}},
        {"subzero",  {{.uint64 = 0}, {.uint64 = 1}}}
    };

    explicit DapAbstractTransactionCommand(const QString &asServiceName, QObject *parent = nullptr);
    ~DapAbstractTransactionCommand();

    QVariant respondToClient(const QVariant &args = QVariant()) override;

    QByteArray addTsdSection(const QByteArray& txJson, const QJsonArray& tsdArray, QString &errorMessage);
    QByteArray addSignSection(const QByteArray& txJson, const QString &walletName, QString &errorMessage);
    QByteArray signTx(const QByteArray& txJson, const QString &walletName, const QString &walletPath, const QString &network,  QString &errorMessage);
    QByteArray sendTx(const QByteArray& json, const QString& nodeUrl);

    static QStringList getUrl(const QString& sourceUrl);
    static QString resolveIpFromName(const QString &domainName);
    static QString getJsonErrors(const QByteArray& json);
protected:
    virtual QByteArray preparationJson(const QVariant& data,  QString& errorMessage) = 0;
    virtual QByteArray createTx(const QVariant& data);
};

#endif // DAPABSTRACTTRANSACTIONCOMMAND_H
