#include "NodeGlobals.h"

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

}

