#ifndef DAPTXCONDREFILL_H
#define DAPTXCONDREFILL_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxCondRefill : public DapAbstractTransactionCommand
{
public:
    explicit DapTxCondRefill(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXCONDREFILL_H
