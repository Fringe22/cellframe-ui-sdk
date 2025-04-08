#pragma once

#include <QObject>
#include <QString>

#include "handlers/DapAbstractCommand.h"

class DapSrvStakeInvalidate : public DapAbstractCommand
{
public:
    explicit DapSrvStakeInvalidate(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

