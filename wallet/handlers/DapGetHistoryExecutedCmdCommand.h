#ifndef DAPGETHISTORYEXECUTEDCMDCOMMAND_H
#define DAPGETHISTORYEXECUTEDCMDCOMMAND_H

#include "DapAbstractCommand.h"

class DapGetHistoryExecutedCmdCommand : public DapAbstractCommand
{
public:
    explicit DapGetHistoryExecutedCmdCommand(const std::string& asServicename);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETHISTORYEXECUTEDCMDCOMMAND_H
