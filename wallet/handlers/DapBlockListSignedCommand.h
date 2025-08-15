#pragma once

#include <QObject>
#include <QString>
#include <QVariant>
#include <QVariantMap>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapBlockListSignedCommand : public DapAbstractCommand
{
    Q_OBJECT
public:
    DapBlockListSignedCommand(const QString &asServicename, QObject *parent = nullptr);

    QVariant respondToClient(const QVariant &args) override;
}; 