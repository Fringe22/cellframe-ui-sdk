#include "DapTransactionController.h"

DapTransactionController::DapTransactionController(QObject *parent)
    : QObject{parent}
{
    init();
}

DapTransactionController::~DapTransactionController()
{

}

DapTransactionController &DapTransactionController::getInstance()
{
    static DapTransactionController instance;
    return instance;
}

void DapTransactionController::init()
{
    addTransaction(DEFAULT, new DapTxDefault());
}

void DapTransactionController::addTransaction(TxType type, DapAbstractTransactionCommand *transaction)
{
    p_transactionList.insert(type, transaction);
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

    return p_transactionList.value(type)->createTx(data, nodeMode);
}
