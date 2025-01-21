#ifndef CELLFRAME_NODE_FS_BASED_IMPL
#define CELLFRAME_NODE_FS_BASED_IMPL


#include <filesystem>
#include <QObject>
#include <QIODevice>
#include <QTcpSocket>
#include <QLocalSocket>
#include <QVariantMap>

#include "../notify/NotificationChannelLocalSocketImpl.h"
#include "../notify/NotificationChannelTcpSocketImpl.h"
#include "../CellframeNode.h"
#include "CommandKeys.h"

namespace cellframe_node
{

namespace fs = std::filesystem;

class CellframeNodeFsBasedImpl: public ICellframeNode {
    public:
        CellframeNodeFsBasedImpl();
        
        virtual bool nodeInstalled() const; //check installation of node package
        virtual CellframeNodeVersion nodeVersion() const; //get node version string
        virtual bool nodeServiceLoaded() const; //check if node is loaded for autostart
        virtual bool nodeRunning() const;       //check if node process is running
        virtual std::vector<CellframeNodeNetwork> networks() const; //node networks status
        virtual std::string configValue(const std::string &config,
                                        const std::string &group,
                                        const std::string &param) const; //get configuration value from node
        virtual std::string setConfigValue(const std::string &config,
                                        const std::string &group,
                                        const std::string &param,
                                        const std::string &value) const; //set configuration value in node

    //write and change node state
        virtual std::string nodeCommand(std::string cmd, bool jsonrpc = true);
        virtual std::string nodeCommand_MAP(QVariantMap cmd_map);
        virtual std::string toolCommand(std::string cmd);
        virtual std::string configCommand(std::string cmd);

        virtual bool nodeServiceLoad();
        virtual bool nodeServiceUnload();
        virtual bool nodeProcessStart();
        virtual bool nodeProcessStop();

        virtual std::shared_ptr<notify::CellframeNotificationChannel> openNotificationChannel();

        std::string remote_node_addr;

    protected:

        void configure(const fs::path &node_bin_path,
                                const fs::path &node_cli_path,
                                const fs::path &node_config_path,
                                const fs::path &node_tool_path,
                                const fs::path &node_maincfg_relative_path);

        void setNodeRpcAddress(const std::string& addr);
        void setIsRemoteNode(bool isRemote) { m_remoteNode = isRemote; }
    protected:

        static const std::string REMOTE_NODE_ADDR;

    private:

        fs::path node_bin_path;
        fs::path node_cli_path;
        fs::path node_config_path;
        fs::path node_tool_path;
        fs::path node_maincfg_relative_path;

        std::string m_node_rpc_addr = "";
        bool m_remoteNode = false;
};

}    
// namespace cellframe_node

#endif
