#include "CellframeNodeLinuxImpl.h"

namespace cellframe_node {


CellframeNodeLinuxImpl::CellframeNodeLinuxImpl(std::string address) : CellframeNodeFsBasedImpl()
{
    if (address == "local") //probably can use a full path to installation from dashboard, when it will support this
    {
        configure(  fs::path("/opt/cellframe-node/bin/cellframe-node"),
                    fs::path("/opt/cellframe-node/bin/cellframe-node-cli"),
                    fs::path("/opt/cellframe-node/bin/cellframe-node-config"),
                    fs::path("/opt/cellframe-node/bin/cellframe-node-tool"),
                    fs::path("/opt/cellframe-node/etc/")
                );
    }
    else if(address == "remote")
    {

    }
    else {throw std::runtime_error("Linux Node Implementation supports only local fs installation for now");}
}

} //namespace cellframe_node
