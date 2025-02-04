#include "CellframeNodeMacosImpl.h"

namespace cellframe_node {

CellframeNodeMacosImpl::CellframeNodeMacosImpl(std::string address)
    : CellframeNodeFsBasedImpl()
{
    if (address == Dap::NodeMode::LOCAL_MODE.toStdString())
    {
        configure(  fs::path("/Applications/CellframeNode.app/Contents/MacOS/cellframe-node"),
                    fs::path("/Applications/CellframeNode.app/Contents/MacOS/cellframe-node-cli"),
                    fs::path("/Applications/CellframeNode.app/Contents/MacOS/cellframe-node-config"),
                    fs::path("/Applications/CellframeNode.app/Contents/MacOS/cellframe-node-tool"),
                    fs::path("/Applications/CellframeNode.app/Contents/Resources/etc/")
                );
        setWalletsPath("/Library/Application Support/CellframeNode/var/lib/wallet");
    }
    else if(address == Dap::NodeMode::REMOTE_MODE.toStdString())
    {
        setWalletsPath("/Applications/" + std::string(DAP_BRAND) + ".app/Resources/data/wallet");
        setNodeRpcAddress(DapNodeMode::getRPCAddress());
        setIsRemoteNode(true);
    }
    else {throw std::runtime_error("Macos Node Implementation supports only local fs installation for now");}
}

} //namespace celflrame_node
