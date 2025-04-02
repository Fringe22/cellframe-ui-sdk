#ifndef DAPABSTRACTTRANSACTIONCOMMAND_H
#define DAPABSTRACTTRANSACTIONCOMMAND_H

#include <QObject>
#include <QVariantMap>


#include "handlers/DapCommandList.h"
#include "DapCoin.h"
#include "SDKInterface/DapWalletInterface.h"
#include "dap_chain_net_tx.h"
#include "handlers/DapAbstractCommand.h"

class DapAbstractTransactionCommand : public DapAbstractCommand
{
    Q_OBJECT
public:

    explicit DapAbstractTransactionCommand(const QString &asServiceName, QObject *parent = nullptr);
    ~DapAbstractTransactionCommand();

   QVariant respondToClient(const QVariant &args = QVariant()) override;

    int getTypeTx();
    void setTypeTx(int type);

    virtual QByteArray preparationJson(const QVariant& data,  QString& errorMessage) = 0;
    virtual QByteArray createTx(const QVariant& data);

    QByteArray signTx(const QByteArray& txJson, const QString &walletName, const QString &walletPath);
    QByteArray calculateChange(const QVariant& data, const QString& nodeMode); //outputs proc
    QByteArray sendTx(const QByteArray& json, const QString& nodeMode);

    bool checkStandartData(const QVariant& data);

protected:
    QString checkParams(QVariantMap& data);

    QString parseUrl(const QString& sourceUrl, QString& url, uint16_t& port);
private:
    QByteArray walletOutputsProcessing(QByteArray resultOutputs, QString amount, QString token, bool isNative = true);

private:
    int p_typeTx{-1};
};

#endif // DAPABSTRACTTRANSACTIONCOMMAND_H
