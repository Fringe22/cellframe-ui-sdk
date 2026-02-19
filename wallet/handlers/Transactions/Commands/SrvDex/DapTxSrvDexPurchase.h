#ifndef DAPTXSRVDEXPURCHASE_H
#define DAPTXSRVDEXPURCHASE_H

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexPurchase : public DapAbstractTransactionCommand
{
public:
    explicit DapTxSrvDexPurchase(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSRVDEXPURCHASE_H
