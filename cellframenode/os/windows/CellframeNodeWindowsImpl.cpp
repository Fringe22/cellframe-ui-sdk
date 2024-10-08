#include "CellframeNodeWindowsImpl.h"

namespace cellframe_node {


CellframeNodeWindowsImpl::CellframeNodeWindowsImpl(std::string address) : CellframeNodeFsBasedImpl()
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
    else {throw std::runtime_error("Windows Node Implementation supports only local fs installation for now");}
}


}