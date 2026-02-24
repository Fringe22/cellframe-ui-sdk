#ifndef DAPREMOVECHAINSORGDBCOMMAND_H
#define DAPREMOVECHAINSORGDBCOMMAND_H

#include "DapAbstractCommand.h"

class DapRemoveChainsOrGdbCommand : public DapAbstractCommand
{
public:
    explicit DapRemoveChainsOrGdbCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPREMOVECHAINSORGDBCOMMAND_H
