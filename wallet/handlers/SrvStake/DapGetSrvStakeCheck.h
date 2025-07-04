#pragma once

#include <QObject>
#include <QString>

#include "DapAbstractCommand.h"

class DapGetSrvStakeCheck : public DapAbstractCommand
{
    Q_OBJECT
public:
    explicit DapGetSrvStakeCheck(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
}; 