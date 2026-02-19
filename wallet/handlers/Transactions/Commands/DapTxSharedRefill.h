#ifndef DAPTXSHAREDREFILL_H
#define DAPTXSHAREDREFILL_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxSharedRefill : public DapAbstractTransactionCommand
{
public:
    explicit DapTxSharedRefill(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSHAREDREFILL_H