#ifndef DAPGETSERVICELIMITSCOMMAND_H
#define DAPGETSERVICELIMITSCOMMAND_H

#include "DapAbstractCommand.h"

class DapGetServiceLimitsCommand : public DapAbstractCommand
{
public:
    explicit DapGetServiceLimitsCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETSERVICELIMITSCOMMAND_H
