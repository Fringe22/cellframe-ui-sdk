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

    /// Update result object with internal data from operation context
    /// Prefers operationContext(), falls back to params for backward compatibility
    void resultObjectUpdate(QJsonObject& resultObject, const QVariantMap& paramsMap);
    
    /// Static version: update result from explicit context (for use outside command)
    static void resultObjectUpdate(QJsonObject& resultObject, 
                                   const OperationContext& ctx,
                                   const QVariantMap& paramsMap);
};
