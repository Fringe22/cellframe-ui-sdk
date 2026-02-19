#ifndef DAPTXSRVDEXPURCHASEAUTO_H
#define DAPTXSRVDEXPURCHASEAUTO_H

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexPurchaseAuto : public DapAbstractTransactionCommand
{
public:
    explicit DapTxSrvDexPurchaseAuto(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSRVDEXPURCHASEAUTO_H
