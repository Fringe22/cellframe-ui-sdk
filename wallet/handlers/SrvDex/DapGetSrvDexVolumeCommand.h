#ifndef DAPGETSRVDEXVOLUMECOMMAND_H
#define DAPGETSRVDEXVOLUMECOMMAND_H

#include <string>

#include "DapAbstractCommand.h"

class DapGetSrvDexVolumeCommand : public DapAbstractCommand
{
public:
    explicit DapGetSrvDexVolumeCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETSRVDEXVOLUMECOMMAND_H
