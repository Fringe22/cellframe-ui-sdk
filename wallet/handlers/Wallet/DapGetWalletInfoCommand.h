#ifndef DAPGETWALLETINFOCOMMAND_H
#define DAPGETWALLETINFOCOMMAND_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QDataStream>
#include <QBuffer>
#include <QTextCodec>

#include "CommandType.h"
#include "DapAbstractCommand.h"

/**
 * @brief Base command for getting wallet info
 * 
 * @note This class uses Template Method pattern with virtual methods:
 * - getAvailableBalance() - overridden in DapGetWalletInfoQueueCommand for queue support
 * - getWalletPath()/isNodeWallet() - overridden for wallet integration
 */
class DapGetWalletInfoCommand : public DapAbstractCommand
{
public:
    DapGetWalletInfoCommand(const QString &asServicename, QObject *parent = nullptr);
    
    /// Force stop all background operations immediately (called during shutdown)
    void forceStopAllOperations() override;
    
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

protected:
    virtual bool getAvailableBalance(const QString& walletAddr, const QString& datoshi, const QString& ticker,
                             QString& availableDatoshi, QString& availableCoins);
    
    /// Get wallet path from IManagerProvider for app wallets (default: empty)
    virtual QString getWalletPath(const QString& walletName);
    
    /// Check if wallet is a node wallet (default: false)
    virtual bool isNodeWallet(const QString& walletName);
};

#endif // DAPGETWALLETINFOCOMMAND_H
