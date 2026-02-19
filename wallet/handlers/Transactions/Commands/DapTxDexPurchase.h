#ifndef DAPTXDEXPURCHASE_H
#define DAPTXDEXPURCHASE_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxDexPurchase : public DapAbstractTransactionCommand
{
public:
    explicit DapTxDexPurchase(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXDEXPURCHASE_H
