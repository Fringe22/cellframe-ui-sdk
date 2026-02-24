#ifndef DAPGETNETWORKSSTATECOMMAND_H
#define DAPGETNETWORKSSTATECOMMAND_H

#include <map>
#include <string>

#include "DapAbstractCommand.h"

class DapGetNetworksStateCommand : public DapAbstractCommand
{
public:
    explicit DapGetNetworksStateCommand(const std::string& name);

    static const std::map<std::string, std::string> s_stateStrings;

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    std::string convertState(const std::string& state);
};

#endif // DAPGETNETWORKSSTATECOMMAND_H
