#ifndef DAPGETFEECOMMAND_H
#define DAPGETFEECOMMAND_H

#include "DapAbstractCommand.h"

class DapGetFeeCommand : public DapAbstractCommand
{
public:
    explicit DapGetFeeCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETFEECOMMAND_H
