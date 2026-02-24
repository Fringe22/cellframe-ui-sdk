#ifndef DAPTXSHAREDTAKE_H
#define DAPTXSHAREDTAKE_H

#pragma once

#include "../base/DapAbstractTransactionCommand.h"

class DapTxSharedTake : public DapAbstractTransactionCommand
{
public:
    explicit DapTxSharedTake(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSHAREDTAKE_H