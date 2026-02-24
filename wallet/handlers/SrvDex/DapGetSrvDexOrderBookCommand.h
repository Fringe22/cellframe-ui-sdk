#ifndef DAPGETSRVDEXORDERBOOKCOMMAND_H
#define DAPGETSRVDEXORDERBOOKCOMMAND_H

#include <string>

#include "DapAbstractCommand.h"

class DapGetSrvDexOrderBookCommand : public DapAbstractCommand
{
public:
    explicit DapGetSrvDexOrderBookCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETSRVDEXORDERBOOKCOMMAND_H
