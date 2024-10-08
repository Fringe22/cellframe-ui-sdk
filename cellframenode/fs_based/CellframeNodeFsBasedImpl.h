#include "../CellframeNode.h"
#include <filesystem>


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
                                                              const std::string &param) const; //get configured network list

    //write and change node state
        virtual std::string nodeCommand(std::string cmd, bool jsonrpc = true);
        virtual std::string toolCommand(std::string cmd);
        virtual std::string configCommand(std::string cmd);

        virtual bool nodeServiceLoad();
        virtual bool nodeServiceUnload();
        virtual bool nodeProcessStart();
        virtual bool nodeProcessStop();

    private:

        fs::path node_bin_path;
        fs::path node_cli_path;
        fs::path node_config_path;
        fs::path node_tool_path;
        fs::path node_maincfg_relative_path;

    protected:
    void configure(const fs::path &node_bin_path, 
                                const fs::path &node_cli_path, 
                                const fs::path &node_config_path, 
                                const fs::path &node_tool_path, 
                                const fs::path &node_maincfg_relative_path);

};

}    
// namespace cellframe_node

