#ifndef DAPGETVPNSERVERLISTCOMMAND_H
#define DAPGETVPNSERVERLISTCOMMAND_H

#include <string>

#include "DapAbstractCommand.h"

class DapGetVpnServerListCommand : public DapAbstractCommand
{
public:
    explicit DapGetVpnServerListCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETVPNSERVERLISTCOMMAND_H
