#ifndef DAPTRANSACTIONCONTROLLER_H
#define DAPTRANSACTIONCONTROLLER_H

#include <QObject>
#include <QMap>

#include "base/DapAbstractTransactionCommand.h"
#include "Commands/DapTxDefault.h"
#include "Commands/DapTxCond.h"
#include "Commands/DapTxDexOrderCreate.h"
#include "Commands/DapTxDexOrderRemove.h"
#include "Commands/DapTxDexPurchase.h"
#include "Commands/DapTxJson.h"
#include "Commands/DapTxStakeDelegate.h"
#include "Commands/DapTxStakeInvalidate.h"
#include "Commands/DapTxStakeLock.h"
#include "Commands/DapTxStakeTake.h"
#include "Commands/DapTxVote.h"
#include "Commands/DapTxVoting.h"

class DapTransactionController : public QObject
{
    Q_OBJECT



public:
    enum TxType{
        UNKNOWN = -1,
        DEFAULT = 0, //tx_create
        COND,
        STAKE_LOCK,
        STAKE_TAKE,
        STAKE_DELEGATE,
        STAKE_INVALIDATE,
        DEX_PURCHASE,
        DEX_ORDER_CREATE,
        DEX_ORDER_REMOVE,
        VOTE,
        VOTING,
        JSON
    };
    explicit DapTransactionController(QObject *parent = nullptr);
    ~DapTransactionController();
    // static DapTransactionController &getInstance();

    QByteArray createTx(QVariant typeTX, QString nodeMode, QVariant data);

private:
    void init();
    void addTransaction(TxType type, DapAbstractTransactionCommand *transaction);


private:

    QMap<TxType, QString> p_typesTx =
    {
        {UNKNOWN,           "Unknown"},
        {DEFAULT,           "Default"},
        {COND,              "Cond"},
        {STAKE_LOCK,        "StakeLock"},
        {STAKE_TAKE,        "StakeTake"},
        {STAKE_DELEGATE,    "StakeDelegate"},
        {STAKE_INVALIDATE,  "StakeInvalidate"},
        {DEX_PURCHASE,      "DexPurchase"},
        {DEX_ORDER_CREATE,  "DepOrderCreate"},
        {DEX_ORDER_REMOVE,  "DexOrderRemove"},
        {VOTE,              "Vote"},
        {VOTING,            "Voting"},
        {JSON,              "Json"}
    };

    QMap<TxType, DapAbstractTransactionCommand*> m_transactionList;
};

#endif // DAPTRANSACTIONCONTROLLER_H
