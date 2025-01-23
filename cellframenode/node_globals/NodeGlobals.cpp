#include "NodeGlobals.h"

namespace DapNodeMode {

NodeMode g_node_mode = (NodeMode)QSettings().value("g_node_mode", REMOTE).toInt();
std::string g_remote_node_addr = "rpc.cellframe.net";

NodeMode getNodeMode()
{
    return g_node_mode;
}

void setNodeMode(NodeMode mode)
{
    g_node_mode = mode;
    QSettings().setValue("g_node_mode", (int)mode);
}

void resetNodeMode()
{
    setNodeMode(REMOTE);
}

}

