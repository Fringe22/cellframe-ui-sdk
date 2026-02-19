#ifndef DAPGETLISTORDERSCOMMAND_H
#define DAPGETLISTORDERSCOMMAND_H

#include <string>

#include "DapAbstractCommand.h"

class DapGetListOrdersCommand : public DapAbstractCommand
{
public:
    struct SrvUid
    {
        std::string vpn = "0x0000000000000001";
        std::string stake = "0x0000000000000013";
    } uids;

    explicit DapGetListOrdersCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPGETLISTORDERSCOMMAND_H
