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

class DapDataManager;
class DapTransactionQueueController;

/**
 * @brief Base command for getting wallet info
 * 
 * @note TODO for Konstantin: This class hierarchy could be improved.
 * Current architecture uses Template Method pattern with virtual getAvailableBalance(),
 * where base class returns false (stub) and DapGetWalletInfoQueueCommand overrides it.
 * 
 * Better alternatives:
 * 1. Single class with bool parameter: useQueueAwareBalance
 * 2. Composition: inject IBalanceCalculator interface
 * 3. Strategy pattern: pass balance calculation strategy to constructor
 * 
 * Example with composition:
 *   class IAvailableBalanceCalculator {
 *       virtual bool calculate(wallet, datoshi, ticker, &outDatoshi, &outCoins) = 0;
 *   };
 *   DapGetWalletInfoCommand(IAvailableBalanceCalculator* calculator = nullptr);
 */
class DapGetWalletInfoCommand : public DapAbstractCommand
{
public:
    DapGetWalletInfoCommand(const QString &asServicename, QObject *helper = nullptr, QObject *parent = nullptr);
    
    /// Force stop all background operations immediately (called during shutdown)
    void forceStopAllOperations() override;
    
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

protected:
    virtual bool getAvailableBalance(const QString& walletAddr, const QString& datoshi, const QString& ticker,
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
