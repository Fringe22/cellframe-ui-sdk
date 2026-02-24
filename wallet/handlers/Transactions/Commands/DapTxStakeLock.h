#ifndef DAPTXSTAKELOCK_H
#define DAPTXSTAKELOCK_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxStakeLock : public DapAbstractTransactionCommand
{
public:
    explicit DapTxStakeLock(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSTAKELOCK_H
