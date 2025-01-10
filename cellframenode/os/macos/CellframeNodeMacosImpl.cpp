#include "CellframeNodeMacosImpl.h"

namespace cellframe_node {

CellframeNodeMacosImpl::CellframeNodeMacosImpl(std::string address) : CellframeNodeFsBasedImpl()
{
    if (address == "local")
    {
        configure(  fs::path("/Applications/CellframeNode.app/Contents/MacOS/cellframe-node"),
                    fs::path("/Applications/CellframeNode.app/Contents/MacOS/cellframe-node-cli"),
                    fs::path("/Applications/CellframeNode.app/Contents/MacOS/cellframe-node-config"),
                    fs::path("/Applications/CellframeNode.app/Contents/MacOS/cellframe-node-tool"),
                    fs::path("/Applications/CellframeNode.app/Contents/Resources/etc/")
                );
    }
    else if(address == "remote")
    {

    }
    else {throw std::runtime_error("Macos Node Implementation supports only local fs installation for now");}
}

} //namespace celflrame_node
