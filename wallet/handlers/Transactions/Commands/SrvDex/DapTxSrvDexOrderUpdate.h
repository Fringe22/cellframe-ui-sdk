#ifndef DAPTXSRVDEXORDERUPDATE_H
#define DAPTXSRVDEXORDERUPDATE_H

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexOrderUpdate : public DapAbstractTransactionCommand
{
public:
    explicit DapTxSrvDexOrderUpdate(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSRVDEXORDERUPDATE_H
