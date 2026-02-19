#ifndef DAPGETSRVDEXSPREADCOMMAND_H
#define DAPGETSRVDEXSPREADCOMMAND_H

#include <string>

#include "DapAbstractCommand.h"

class DapGetSrvDexSpreadCommand : public DapAbstractCommand
{
public:
    explicit DapGetSrvDexSpreadCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETSRVDEXSPREADCOMMAND_H
