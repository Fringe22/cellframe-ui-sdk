#ifndef DAPTXSTAKEINVALIDATE_H
#define DAPTXSTAKEINVALIDATE_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxStakeInvalidate : public DapAbstractTransactionCommand
{
public:
    explicit DapTxStakeInvalidate(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSTAKEINVALIDATE_H
