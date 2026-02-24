#ifndef DAPGETNETWORKSTATUSCOMMAND_H
#define DAPGETNETWORKSTATUSCOMMAND_H

#include "DapAbstractCommand.h"

class DapGetNetworkStatusCommand : public DapAbstractCommand
{
public:
    static constexpr const char* NAME = "name";
    static constexpr const char* STATE = "state";
    static constexpr const char* TARGET_STATE = "targetState";
    static constexpr const char* ACTIVE_LINKS_COUNT = "activeLinksCount";
    static constexpr const char* LINKS_COUNT = "linksCount";
    static constexpr const char* NODE_ADDRESS = "nodeAddress";

    explicit DapGetNetworkStatusCommand(const std::string& name);

    void forceStopAllOperations() override;

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETNETWORKSTATUSCOMMAND_H
