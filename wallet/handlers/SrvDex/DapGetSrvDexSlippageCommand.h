#ifndef DAPGETSRVDEXSLIPPAGECOMMAND_H
#define DAPGETSRVDEXSLIPPAGECOMMAND_H

#include <string>

#include "DapAbstractCommand.h"

class DapGetSrvDexSlippageCommand : public DapAbstractCommand
{
public:
    explicit DapGetSrvDexSlippageCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETSRVDEXSLIPPAGECOMMAND_H
