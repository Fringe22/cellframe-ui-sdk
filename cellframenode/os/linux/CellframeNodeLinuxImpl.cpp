#include "CellframeNodeLinuxImpl.h"

namespace cellframe_node {


CellframeNodeLinuxImpl::CellframeNodeLinuxImpl(std::string address)
    : CellframeNodeFsBasedImpl()
{
    if (address == Dap::NodeMode::LOCAL_MODE.toStdString()) //probably can use a full path to installation from dashboard, when it will support this
    {
        configure(  fs::path("/opt/cellframe-node/bin/cellframe-node"),
                    fs::path("/opt/cellframe-node/bin/cellframe-node-cli"),
                    fs::path("/opt/cellframe-node/bin/cellframe-node-config"),
                    fs::path("/opt/cellframe-node/bin/cellframe-node-tool"),
                    fs::path("/opt/cellframe-node/etc/")
                );
    }
    else if(address == Dap::NodeMode::REMOTE_MODE.toStdString())
    {
        setNodeRpcAddress("http://" + REMOTE_NODE_ADDR);
        setIsRemoteNode(true);
    }
    else {throw std::runtime_error("Linux Node Implementation supports only local fs installation for now");}
}

} //namespace cellframe_node
