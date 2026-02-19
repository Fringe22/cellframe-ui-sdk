#ifndef DAPGETSRVDEXTVLCOMMAND_H
#define DAPGETSRVDEXTVLCOMMAND_H

#include <string>

#include "DapAbstractCommand.h"

class DapGetSrvDexTvlCommand : public DapAbstractCommand
{
public:
    explicit DapGetSrvDexTvlCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETSRVDEXTVLCOMMAND_H
