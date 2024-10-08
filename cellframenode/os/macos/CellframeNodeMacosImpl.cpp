#include "CellframeNodeMacosImpl.h"

namespace cellframe_node {


CellframeNodeMacosImpl::CellframeNodeMacosImpl(std::string address) : CellframeNodeFsBasedImpl()
{
    if (address == "local")
    {
        configure(  fs::path("/opt/cellframe-node/bin/cellframe-node"),
                    fs::path("/opt/cellframe-node/bin/cellframe-node-cli"),
                    fs::path("/opt/cellframe-node/bin/cellframe-node-config"),
                    fs::path("/opt/cellframe-node/bin/cellframe-node-tool"),
                    fs::path("/opt/cellframe-node/etc/")
                );
    }
    else {throw std::runtime_error("Macos Node Implementation supports only local fs installation for now");}
}


}