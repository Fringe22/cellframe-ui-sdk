#include "DapTransactionController.h"

DapTransactionController::DapTransactionController(QObject *parent)
    : QObject{parent}
{
    init();
}

DapTransactionController::~DapTransactionController()
{
    for(auto* command: m_transactionList)
    {
        delete command;
    }
}

// DapTransactionController &DapTransactionController::getInstance()
// {
//     static DapTransactionController instance;
//     return instance;
// }

void DapTransactionController::init()
{
    // addTransaction(DEFAULT, new DapTxCreate());
    // addTransaction(COND, new DapTxCond());
    // addTransaction(STAKE_LOCK, new DapTxStakeLock());
    // addTransaction(STAKE_TAKE, new DapTxStakeTake());
    // addTransaction(STAKE_DELEGATE, new DapTxStakeDelegate());
    // addTransaction(STAKE_INVALIDATE, new DapTxStakeInvalidate());
    // addTransaction(DEX_PURCHASE, new DapTxDexPurchase());
    // addTransaction(DEX_ORDER_CREATE, new DapTxDexOrderCreate());
    // addTransaction(DEX_ORDER_REMOVE, new DapTxDexOrderRemove());
    // addTransaction(VOTE, new DapTxVote());
    // addTransaction(VOTING, new DapTxVoting());
    // addTransaction(JSON, new DapTxJson());
}

void DapTransactionController::addTransaction(TxType type, DapAbstractTransactionCommand *transaction)
{
    m_transactionList.insert(type, transaction);
    transaction->setTypeTx(type);
}

QByteArray DapTransactionController::createTx(QVariant typeTX, QString nodeMode, QVariant data)
{
    TxType type = p_typesTx.key(typeTX.toString(), UNKNOWN);

    if(p_typesTx.contains((TxType)typeTX.toInt()))
    {
        type = (TxType)typeTX.toInt();
    }
    else if(type == UNKNOWN)
    {
        qWarning()<<"Error. Unknown TX type";
        return QByteArray();
    }
    return "";
    // return m_transactionList.value(type)->createTx(data, nodeMode);
}
