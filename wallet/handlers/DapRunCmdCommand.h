#ifndef DAPRUNCMDCOMMAND_H
#define DAPRUNCMDCOMMAND_H

#include "DapAbstractCommand.h"

class DapRunCmdCommand : public DapAbstractCommand
{
public:
    explicit DapRunCmdCommand(const std::string& asServicename);

    void forceStopAllOperations() override;

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPRUNCMDCOMMAND_H
