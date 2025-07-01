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

    explicit DapAbstractTransactionCommand(const QString &asServiceName, QObject *parent = nullptr);
    ~DapAbstractTransactionCommand();

    QVariant respondToClient(const QVariant &args = QVariant()) override;

    QByteArray addTsdSection(const QByteArray& txJson, const QJsonArray& tsdArray, QString &errorMessage);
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
