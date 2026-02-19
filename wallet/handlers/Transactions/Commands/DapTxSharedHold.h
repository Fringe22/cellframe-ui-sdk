#ifndef DAPTXSHAREDHOLD_H
#define DAPTXSHAREDHOLD_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxSharedHold : public DapAbstractTransactionCommand
{
public:
    explicit DapTxSharedHold(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSHAREDHOLD_H