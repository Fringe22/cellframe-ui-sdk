#ifndef DAPGETSRVDEXPAIRSCOMMAND_H
#define DAPGETSRVDEXPAIRSCOMMAND_H

#include <string>

#include "DapAbstractCommand.h"

class DapGetSrvDexPairsCommand : public DapAbstractCommand
{
public:
    explicit DapGetSrvDexPairsCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETSRVDEXPAIRSCOMMAND_H
