#ifndef DAPNODEDUMPCOMMAND_H
#define DAPNODEDUMPCOMMAND_H

#include "DapAbstractCommand.h"

class DapNodeDumpCommand : public DapAbstractCommand
{
public:
    explicit DapNodeDumpCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

    void forceStopAllOperations() override;
};

#endif // DAPNODEDUMPCOMMAND_H
