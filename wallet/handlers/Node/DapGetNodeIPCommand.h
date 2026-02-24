#ifndef DAPGETNODEIPCOMMAND_H
#define DAPGETNODEIPCOMMAND_H

#include "DapAbstractCommand.h"

class DapGetNodeIPCommand : public DapAbstractCommand
{
public:
    explicit DapGetNodeIPCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETNODEIPCOMMAND_H
