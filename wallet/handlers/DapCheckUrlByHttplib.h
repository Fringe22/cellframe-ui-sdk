#pragma once

#include "DapAbstractCommand.h"
#include "handlers/Factory/DapWorkerFactory.h"

class DapCheckUrlByHttplib : public DapAbstractCommand
{
public:
    DapCheckUrlByHttplib(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};