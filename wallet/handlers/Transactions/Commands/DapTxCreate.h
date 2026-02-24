#ifndef DAPTXCREATE_H
#define DAPTXCREATE_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxCreate : public DapAbstractTransactionCommand
{
public:
    explicit DapTxCreate(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXCREATE_H
