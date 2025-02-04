#ifndef NODEGLOBALS_H
#define NODEGLOBALS_H

#include <QtGlobal>
#include <QSettings>

namespace DapNodeMode {

enum NodeMode{
    LOCAL = 0,
    REMOTE = 1
};

extern NodeMode g_node_mode;
extern std::string g_remote_node_addr;

extern NodeMode getNodeMode();
extern void setNodeMode(NodeMode mode);
extern void resetNodeMode();

extern std::string getRPCAddress();
extern void setRPCAddress(std::string address);
extern void resetRPCAddress();

}

#endif // NODEGLOBALS_H
