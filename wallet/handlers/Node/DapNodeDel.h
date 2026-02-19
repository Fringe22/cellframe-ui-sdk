#ifndef DAPNODEDEL_H
#define DAPNODEDEL_H

#include "DapAbstractCommand.h"

class DapNodeDel : public DapAbstractCommand
{
public:
    explicit DapNodeDel(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPNODEDEL_H
