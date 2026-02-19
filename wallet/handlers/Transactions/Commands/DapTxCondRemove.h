#ifndef DAPTXCONDREMOVE_H
#define DAPTXCONDREMOVE_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxCondRemove : public DapAbstractTransactionCommand
{
public:
    explicit DapTxCondRemove(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXCONDREMOVE_H
