#pragma once

#include <QString>

#include "handlers/DapAbstractCommand.h"

class DapTransactionBaseCommand : public DapAbstractCommand
{
public:
    DapTransactionBaseCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

    QString checkParams(QVariantMap& data);
};

