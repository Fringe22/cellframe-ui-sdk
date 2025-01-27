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
        setWalletsPath("/Applications/CellframeNode.app/Contents/Resources/var/lib/wallet");
    }
    else if(address == Dap::NodeMode::REMOTE_MODE.toStdString())
    {
        setWalletsPath(QString("/Applications/" + std::string(DAP_BRAND) + ".app/Contents/Resources/var/lib/wallet").toStdString());
        setNodeRpcAddress(QString("http://" + REMOTE_NODE_ADDR).toStdString());
        setIsRemoteNode(true);
    }
    else {throw std::runtime_error("Macos Node Implementation supports only local fs installation for now");}
}

} //namespace celflrame_node
