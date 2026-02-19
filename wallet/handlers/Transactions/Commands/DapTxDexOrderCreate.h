#ifndef DAPTXDEXORDERCREATE_H
#define DAPTXDEXORDERCREATE_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxDexOrderCreate : public DapAbstractTransactionCommand
{
public:
    explicit DapTxDexOrderCreate(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXDEXORDERCREATE_H
