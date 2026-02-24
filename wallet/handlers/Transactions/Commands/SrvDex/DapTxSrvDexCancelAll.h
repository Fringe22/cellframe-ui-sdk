#ifndef DAPTXSRVDEXCANCELALL_H
#define DAPTXSRVDEXCANCELALL_H

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexCancelAll : public DapAbstractTransactionCommand
{
public:
    explicit DapTxSrvDexCancelAll(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSRVDEXCANCELALL_H
