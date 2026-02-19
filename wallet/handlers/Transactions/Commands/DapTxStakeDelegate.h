#ifndef DAPTXSTAKEDELEGATE_H
#define DAPTXSTAKEDELEGATE_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxStakeDelegate : public DapAbstractTransactionCommand
{
public:
    explicit DapTxStakeDelegate(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSTAKEDELEGATE_H
