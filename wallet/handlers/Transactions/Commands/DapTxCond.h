#ifndef DAPTXCOND_H
#define DAPTXCOND_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxCond : public DapAbstractTransactionCommand
{
public:
    explicit DapTxCond(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXCOND_H
