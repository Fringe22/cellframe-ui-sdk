#ifndef DAPTXSRVDEXPURCHASEMULTI_H
#define DAPTXSRVDEXPURCHASEMULTI_H

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexPurchaseMulti : public DapAbstractTransactionCommand
{
public:
    explicit DapTxSrvDexPurchaseMulti(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSRVDEXPURCHASEMULTI_H
