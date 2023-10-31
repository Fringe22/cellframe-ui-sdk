#pragma once

#include <QProcess>
#include "DapErrors.h"
#include "DapCreateTransactionCommand.h"
#include <QDateTime>
#include <QSettings>
#include "DapGetTransactionsHistoryCommand.h"

class DapCreateTransactionCommandStack : public DapCreateTransactionCommand
{
public:
    DapCreateTransactionCommandStack(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

