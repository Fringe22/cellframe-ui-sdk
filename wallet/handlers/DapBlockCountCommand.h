#ifndef DAPBLOCKCOUNTCOMMAND_H
#define DAPBLOCKCOUNTCOMMAND_H

#include "DapAbstractCommand.h"

class DapBlockCountCommand : public DapAbstractCommand
{
public:
    explicit DapBlockCountCommand(const std::string& asServicename);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPBLOCKCOUNTCOMMAND_H
