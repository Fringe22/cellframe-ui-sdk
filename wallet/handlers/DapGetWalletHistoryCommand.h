#ifndef DAPGETWALLETHISTORYCOMMAND_H
#define DAPGETWALLETHISTORYCOMMAND_H

#include "DapGetWalletHistoryCommandBase.h"

class DapGetWalletHistoryCommand : public DapGetWalletHistoryCommandBase
{
    Q_OBJECT

public:
    DapGetWalletHistoryCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

    QJsonArray getQueueTransactions(const QString& walletName);
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

    void transactionFromQueudAdded(const QVariant& args);

    void queueDataUpdate(const QVariant &data);
protected:
    void mempoolTransactionMoved(const QString& walletAddr, const QString& hash, const QString& ladgerTs = "") override;

signals:
    void transactionMoved(const QVariant& params);

private:
    QByteArray _lastResult;
    // bool isWalletActivated(QString wallet);
    ///  walletAddr    hash     isNeedTest
    QMap<QString, QPair<QString, bool>> m_transactionFromQueued;
};

#endif // DAPGETWALLETHISTORYCOMMAND_H
