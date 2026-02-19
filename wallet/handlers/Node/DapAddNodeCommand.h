#ifndef DAPADDNODECOMMAND_H
#define DAPADDNODECOMMAND_H

#include "DapAbstractCommand.h"

class DapAddNodeCommand : public DapAbstractCommand
{
public:
    explicit DapAddNodeCommand(const std::string& name);

    void forceStopAllOperations() override;

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPADDNODECOMMAND_H
