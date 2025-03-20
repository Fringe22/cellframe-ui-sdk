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

QString getNodeModeString()
{
    return g_node_mode == NodeMode::LOCAL ? Dap::NodeMode::LOCAL_MODE : Dap::NodeMode::REMOTE_MODE;
}

}

