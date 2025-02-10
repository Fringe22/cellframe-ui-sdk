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
        setWalletsPath("/Library/Application\ Support/CellframeNode/var/lib/wallet");
    }
    else if(address == Dap::NodeMode::REMOTE_MODE.toStdString())
    {
        char * l_username = NULL;
        exec_with_ret(&l_username,"whoami|tr -d '\n'");
        if (!l_username)
        {
            qWarning() << "Fatal Error: Can't obtain username";
        }

        QString walletsPath = QString("/Users/%1/Library/Application\ Support/%2/data/wallet").arg(l_username).arg(DAP_BRAND);

        setWalletsPath(walletsPath.toStdString());
        setNodeRpcAddress(DapNodeMode::getRPCAddress());
        setIsRemoteNode(true);
    }
    else {throw std::runtime_error("Macos Node Implementation supports only local fs installation for now");}
}

} //namespace celflrame_node
