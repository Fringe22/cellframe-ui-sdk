#pragma once

#include <QString>

#include "DapAbstractCommand.h"

class DapTransactionBaseCommand : public DapAbstractCommand
{
public:
    DapTransactionBaseCommand(const QString &asServicename, QObject *parent = nullptr);

    static QString checkParams(QVariantMap& data);
    
    /// Force stop all background operations immediately (called during shutdown)
    void forceStopAllOperations() override;
protected:
    void resultObjectUpdate(QJsonObject& resultObject, const QVariantMap& paramsMap);
};

