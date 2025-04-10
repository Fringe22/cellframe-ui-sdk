#ifndef DAPCREATETRANSACTIONCOMMAND_H
#define DAPCREATETRANSACTIONCOMMAND_H

#include <QProcess>
#include "handlers/Transactions/DapTransactionBaseCommand.h"
#include <QDateTime>
#include "DapErrors.h"

class DapCreateTransactionCommand : public DapTransactionBaseCommand
{
public:
    static const QString SUCCESS;
    static const QString TO_QUEUE;
    static const QString TX_HASH;
    static const QString ERROR_MESSAGE;

    static const QString WALLET_NAME;
    static const QString NETWORK;
    static const QString RECIEVER_ADDRESS;
    static const QString AMOUNT;
    static const QString TOKEN;

    static const QString TIME;
    static const QString ADDRESS;
    static const QString HASH;
    static const QString STATE;
    static const QString INCOME_TYPE;

    DapCreateTransactionCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPCREATETRANSACTIONCOMMAND_H
