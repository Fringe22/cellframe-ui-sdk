#ifndef DAPGETLISTTOKENSCOMMAND_H
#define DAPGETLISTTOKENSCOMMAND_H

#include "DapAbstractCommand.h"

class DapGetListTokensCommand : public DapAbstractCommand
{
public:
    explicit DapGetListTokensCommand(const std::string& asServicename);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETLISTTOKENSCOMMAND_H
