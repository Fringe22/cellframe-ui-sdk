#ifndef DAPNODERESTART_H
#define DAPNODERESTART_H

#include "DapAbstractCommand.h"

class DapNodeRestart : public DapAbstractCommand
{
public:
    explicit DapNodeRestart(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPNODERESTART_H
