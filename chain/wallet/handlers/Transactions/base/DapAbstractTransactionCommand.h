#ifndef DAPABSTRACTTRANSACTIONCOMMAND_H
#define DAPABSTRACTTRANSACTIONCOMMAND_H

#include <QObject>
#include <QVariantMap>


#include "../../DapCommandList.h"
#include "../../DapTypes/DapCoin.h"
#include "SDKInterface/DapWalletInterface.h"
#include "dap_chain_net_tx.h"

class DapAbstractTransactionCommand : public QObject
{
    Q_OBJECT
public:

    struct WalletData{
        QString name{""};
        QString path{""};
        QString password{""};
    };


    explicit DapAbstractTransactionCommand(QObject *parent = nullptr);
    ~DapAbstractTransactionCommand();

    int getTypeTx();
    void setTypeTx(int type);

    virtual QByteArray preparationJson(QVariant data, QVariant change) = 0;
    virtual QByteArray createTx(QVariant data, QString nodeMode) = 0;

    QByteArray signTx(QByteArray txJson, WalletData walletData, QString nodeMode);
    QByteArray calculateChange(QVariant data, QString nodeMode); //outputs proc
    QByteArray sendTx(QByteArray json, QString nodeMode);

    bool checkStandartData(QVariant data);

private:
    QByteArray walletOutputsProcessing(QByteArray resultOutputs, QString amount, QString token, bool isNative = true);

private:
    DapCommandList *p_cmdList;
    int p_typeTx{-1};


};

#endif // DAPABSTRACTTRANSACTIONCOMMAND_H
