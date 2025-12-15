#ifndef DAPGETWALLETINFOCOMMAND_H
#define DAPGETWALLETINFOCOMMAND_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QDataStream>
#include <QBuffer>
#include <QTextCodec>
#include <QPointer>

#include "CommandType.h"
#include "DapAbstractCommand.h"
#include "DapTransactionQueueController.h"

class DapDataManager;

class DapGetWalletInfoCommand : public DapAbstractCommand
{
public:
    DapGetWalletInfoCommand(const QString &asServicename, QObject *helper = nullptr, QObject *parent = nullptr);
    
    /// Force stop all background operations immediately (called during shutdown)
    void forceStopAllOperations() override;
    
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    bool getAvailableBalance(const QString& walletAddr, const QString& datoshi, const QString& ticker,
                             QString& availableDatoshi, QString& availableCoins);
    
    /// Get wallet path from DataManager for app wallets
    QString getWalletPath(const QString& walletName) const;
    
    /// Check if wallet is a node wallet
    bool isNodeWallet(const QString& walletName) const;
    
private:
    QPointer<DapTransactionQueueController> m_queueController = nullptr;
    QPointer<DapDataManager> m_dataManager = nullptr;
};

#endif // DAPGETWALLETINFOCOMMAND_H
