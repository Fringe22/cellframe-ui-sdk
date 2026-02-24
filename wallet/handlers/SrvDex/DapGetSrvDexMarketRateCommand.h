#ifndef DAPGETSRVDEXMARKETRATECOMMAND_H
#define DAPGETSRVDEXMARKETRATECOMMAND_H

#include <string>

#include "DapAbstractCommand.h"

class DapGetSrvDexMarketRateCommand : public DapAbstractCommand
{
public:
    explicit DapGetSrvDexMarketRateCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETSRVDEXMARKETRATECOMMAND_H
