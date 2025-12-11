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

class DapGetWalletInfoCommand : public DapAbstractCommand
{
public:
    DapGetWalletInfoCommand(const QString &asServicename, QObject *parent = nullptr);
    
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

protected:
    /// Calculate available balance considering pending transactions in queue
    /// Override in derived class to provide queue-aware implementation
    virtual bool getAvailableBalance(const QString& walletAddr, const QString& datoshi, const QString& ticker,
                                     QString& availableDatoshi, QString& availableCoins);
};

#endif // DAPGETWALLETINFOCOMMAND_H
