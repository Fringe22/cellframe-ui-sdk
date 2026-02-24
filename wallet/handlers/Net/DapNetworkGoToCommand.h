#ifndef DAPNETWORKGOTOCOMMAND_H
#define DAPNETWORKGOTOCOMMAND_H

#include "DapAbstractCommand.h"

class DapNetworkGoToCommand : public DapAbstractCommand
{
public:
    static constexpr const char* NETWORK_NAME = "name";
    static constexpr const char* STATE = "state";
    static constexpr const char* TARGET_STATE = "targetState";

    explicit DapNetworkGoToCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPNETWORKGOTOCOMMAND_H
