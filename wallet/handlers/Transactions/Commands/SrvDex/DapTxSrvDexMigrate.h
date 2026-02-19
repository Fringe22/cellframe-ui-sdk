#ifndef DAPTXSRVDEXMIGRATE_H
#define DAPTXSRVDEXMIGRATE_H

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexMigrate : public DapAbstractTransactionCommand
{
public:
    explicit DapTxSrvDexMigrate(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSRVDEXMIGRATE_H
