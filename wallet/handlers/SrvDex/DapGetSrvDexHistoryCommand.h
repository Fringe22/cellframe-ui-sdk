#ifndef DAPGETSRVDEXHISTORYCOMMAND_H
#define DAPGETSRVDEXHISTORYCOMMAND_H

#include <string>

#include "DapAbstractCommand.h"

class DapGetSrvDexHistoryCommand : public DapAbstractCommand
{
public:
    explicit DapGetSrvDexHistoryCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETSRVDEXHISTORYCOMMAND_H
