#ifndef DAPTXSRVDEXORDERREMOVE_H
#define DAPTXSRVDEXORDERREMOVE_H

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexOrderRemove : public DapAbstractTransactionCommand
{
public:
    explicit DapTxSrvDexOrderRemove(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSRVDEXORDERREMOVE_H













