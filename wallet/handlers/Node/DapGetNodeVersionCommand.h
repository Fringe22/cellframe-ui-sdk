#ifndef DAPGETNODEVERSIONCOMMAND_H
#define DAPGETNODEVERSIONCOMMAND_H

#include "DapAbstractCommand.h"

class DapGetNodeVersionCommand : public DapAbstractCommand
{
public:
    static constexpr const char* MESSAGE = "message";
    static constexpr const char* LAST_VERSION = "lastVersion";

    explicit DapGetNodeVersionCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETNODEVERSIONCOMMAND_H
