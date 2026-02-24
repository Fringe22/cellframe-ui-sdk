#ifndef DAPTXSTAKETAKE_H
#define DAPTXSTAKETAKE_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxStakeTake : public DapAbstractTransactionCommand
{
public:
    explicit DapTxStakeTake(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSTAKETAKE_H
