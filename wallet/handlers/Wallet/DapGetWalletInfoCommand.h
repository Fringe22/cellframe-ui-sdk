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

class DapGetWalletInfoCommand : public DapAbstractCommand
{
public:
    DapGetWalletInfoCommand(const QString &asServicename, QObject *queueController = nullptr, QObject *parent = nullptr);
    
    /// Force stop all background operations immediately (called during shutdown)
    void forceStopAllOperations() override;
    
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    bool getAvailableBalance(const QString& walletAddr, const QString& datoshi, const QString& ticker,
                             QString& availableDatoshi, QString& availableCoins);
private:
    QPointer<DapTransactionQueueController> m_queueController = nullptr;
};

#endif // DAPGETWALLETINFOCOMMAND_H
