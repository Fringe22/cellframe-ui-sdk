#include "NodeGlobals.h"
#include "CommandKeys.h"

namespace DapNodeMode {

NodeMode g_node_mode =  REMOTE;
std::string g_remote_node_addr = "rpc.cellframe.net";

NodeMode getNodeMode()
{
    return g_node_mode;
}

void setNodeMode(NodeMode mode)
{
    g_node_mode = mode;
}

void resetNodeMode()
{
    setNodeMode(REMOTE);
}

std::string getRPCAddress()
{
    return g_remote_node_addr;
}

void setRPCAddress(std::string address)
{
    g_remote_node_addr = address;
}

void resetRPCAddress()
{
    g_remote_node_addr = "rpc.cellframe.net";
}

QString getNodeUrl()
{
    if(g_node_mode == NodeMode::LOCAL)
    {
        return Dap::NodeMode::LOCAL_MODE;
    }
    return QString::fromStdString(g_remote_node_addr);
}

QString getNodeModeString()
{
    switch (g_node_mode) {
    case NodeMode::LOCAL:
        return Dap::NodeMode::LOCAL_MODE;
    case NodeMode::REMOTE:
        return Dap::NodeMode::REMOTE_MODE;
    case NodeMode::LIGHT:
        return Dap::NodeMode::LIGHT_MODE;
    default:
        break;
    }
    return Dap::NodeMode::LOCAL_MODE;
}

}

