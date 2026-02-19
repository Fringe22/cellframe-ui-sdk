#ifndef DAPNETIDCOMMAND_H
#define DAPNETIDCOMMAND_H

#include "DapAbstractCommand.h"

class DapNetIdCommand : public DapAbstractCommand
{
public:
    explicit DapNetIdCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPNETIDCOMMAND_H
