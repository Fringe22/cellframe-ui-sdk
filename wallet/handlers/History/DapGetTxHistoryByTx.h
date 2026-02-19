#ifndef DAPGETTXHISTORYBYTX_H
#define DAPGETTXHISTORYBYTX_H

#include "DapAbstractCommand.h"

class DapGetTxHistoryByTx : public DapAbstractCommand
{
public:
    explicit DapGetTxHistoryByTx(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETTXHISTORYBYTX_H
