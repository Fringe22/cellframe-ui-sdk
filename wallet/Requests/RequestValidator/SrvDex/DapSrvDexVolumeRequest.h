#pragma once

#include "DapRequestBase.h"

class DapSrvDexVolumeRequest : public DapRequestBase
{
public:
    DapSrvDexVolumeRequest() = default;
    explicit DapSrvDexVolumeRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvDexVolumeRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
