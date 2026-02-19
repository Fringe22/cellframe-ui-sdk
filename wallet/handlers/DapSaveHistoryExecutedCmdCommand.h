#ifndef DAPSAVEHISTORYEXECUTEDCMDCOMMAND_H
#define DAPSAVEHISTORYEXECUTEDCMDCOMMAND_H

#include "DapAbstractCommand.h"

class DapSaveHistoryExecutedCmdCommand : public DapAbstractCommand
{
public:
    explicit DapSaveHistoryExecutedCmdCommand(const std::string& asServicename);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPSAVEHISTORYEXECUTEDCMDCOMMAND_H
