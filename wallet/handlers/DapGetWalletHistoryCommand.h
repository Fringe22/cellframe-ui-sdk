#ifndef DAPGETWALLETHISTORYCOMMAND_H
#define DAPGETWALLETHISTORYCOMMAND_H

#include "DapGetWalletHistoryCommandBase.h"
#include "TransactionQueue/DapTransactionQueueController.h"
#include <QPointer>

class DapGetWalletHistoryCommand : public DapGetWalletHistoryCommandBase
{
    Q_OBJECT

public:
    DapGetWalletHistoryCommand(const QString &asServicename, QObject *queueController = nullptr, QObject *parent = nullptr);

    QJsonArray getQueueTransactions(const QString& walletName);
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

protected:
    void mempoolTransactionMoved(const QString& walletAddr, const QString& hash, const QString& ladgerTs = "") override;

signals:
    void transactionMoved(const QString& walletAddr, const QString& hash, const QString& ladgerTs);

private:
    QPointer<DapTransactionQueueController> m_queueController = nullptr;

};

#endif // DAPGETWALLETHISTORYCOMMAND_H
