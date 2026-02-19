#ifndef DAPCREATEVPNORDER_H
#define DAPCREATEVPNORDER_H

#include "DapAbstractCommand.h"

class DapCreateVPNOrder : public DapAbstractCommand
{
public:
    explicit DapCreateVPNOrder(const std::string& asServicename);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPCREATEVPNORDER_H
