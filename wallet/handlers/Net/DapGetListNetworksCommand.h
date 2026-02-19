#ifndef DAPGETLISTNETWORKSCOMMAND_H
#define DAPGETLISTNETWORKSCOMMAND_H

#include "DapAbstractCommand.h"

class DapGetListNetworksCommand : public DapAbstractCommand
{
public:
    explicit DapGetListNetworksCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETLISTNETWORKSCOMMAND_H
