#pragma once

#include <QObject>

#include "DapAbstractCommand.h"

class DapGetNodeVersionCommand : public DapAbstractCommand
{
public:
    explicit DapGetNodeVersionCommand(const QString &asServicename, QObject *parent = nullptr);
public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;
    const QString MESSAGE = "message";
    const QString LAST_VERSION = "lastVersion";
};
