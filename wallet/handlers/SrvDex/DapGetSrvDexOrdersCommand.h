#ifndef DAPGETSRVDEXORDERSCOMMAND_H
#define DAPGETSRVDEXORDERSCOMMAND_H

#include <string>

#include "DapAbstractCommand.h"

class DapGetSrvDexOrdersCommand : public DapAbstractCommand
{
public:
    explicit DapGetSrvDexOrdersCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETSRVDEXORDERSCOMMAND_H
