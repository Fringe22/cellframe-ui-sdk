#pragma once

#include <string>

#include "DapAbstractCommand.h"
#include <DapJsonCpp/DapJsonDocument.h>

class DapTransactionBaseCommand : public DapAbstractCommand
{
public:
    explicit DapTransactionBaseCommand(const std::string& name);

    std::string checkParams(DapJsonObject& data);

    /// Force stop all background operations immediately (called during shutdown)
    void forceStopAllOperations() override;

    /// Update result object with internal data from operation context
    /// Prefers operationContext(), falls back to params for backward compatibility
    void resultObjectUpdate(DapJsonObject& resultObject, const DapJsonObject& paramsMap);

    /// Static version: update result from explicit context (for use outside command)
    static void resultObjectUpdate(DapJsonObject& resultObject,
                                  const OperationContext& ctx,
                                  const DapJsonObject& paramsMap);
};
