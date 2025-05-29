#pragma once

#include "DapAbstractCommand.h"
#include "Factory/DapWorkerFactory.h"

class DapCheckUrlByHttplib : public DapAbstractCommand
{
public:
    DapCheckUrlByHttplib(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};