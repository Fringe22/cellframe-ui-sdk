#pragma once

#include <QProcess>
#include "DapErrors.h"
#include "DapXchangeOrderCreate.h"
#include <QDateTime>
#include <QSettings>
#include "DapGetTransactionsHistoryCommand.h"

class DapXchangeOrderCreateStack : public DapXchangeOrderCreate
{
public:
    DapXchangeOrderCreateStack(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
    const QString TO_QUEUE = "toQueue";
};

