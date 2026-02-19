#ifndef DAPNODELISTCOMMAND_H
#define DAPNODELISTCOMMAND_H

#include "DapAbstractCommand.h"

class DapNodeListCommand : public DapAbstractCommand
{
public:
    explicit DapNodeListCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPNODELISTCOMMAND_H
