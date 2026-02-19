#pragma once

#include "../base/DapAbstractTransactionCommand.h"

class DapTxOrderStaker : public DapAbstractTransactionCommand
{
public:
    explicit DapTxOrderStaker(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};
