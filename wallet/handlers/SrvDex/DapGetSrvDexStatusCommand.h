#ifndef DAPGETSRVDEXSTATUSCOMMAND_H
#define DAPGETSRVDEXSTATUSCOMMAND_H

#include <string>

#include "DapAbstractCommand.h"

class DapGetSrvDexStatusCommand : public DapAbstractCommand
{
public:
    explicit DapGetSrvDexStatusCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETSRVDEXSTATUSCOMMAND_H
