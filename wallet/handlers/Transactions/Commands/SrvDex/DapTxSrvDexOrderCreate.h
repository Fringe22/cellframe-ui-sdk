#ifndef DAPTXSRVDEXORDERCREATE_H
#define DAPTXSRVDEXORDERCREATE_H

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexOrderCreate : public DapAbstractTransactionCommand
{
public:
    explicit DapTxSrvDexOrderCreate(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSRVDEXORDERCREATE_H













