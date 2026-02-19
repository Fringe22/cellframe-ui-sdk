#ifndef DAPGETSRVDEXFINDMATCHESCOMMAND_H
#define DAPGETSRVDEXFINDMATCHESCOMMAND_H

#include <string>

#include "DapAbstractCommand.h"

class DapGetSrvDexFindMatchesCommand : public DapAbstractCommand
{
public:
    explicit DapGetSrvDexFindMatchesCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETSRVDEXFINDMATCHESCOMMAND_H
