#ifndef DAPPATHDEFINES_H
#define DAPPATHDEFINES_H

#include <string>

#ifdef _WIN32
#include "registry.h"
#endif

namespace Dap {

namespace UiSdkDefines {

#if defined(__APPLE__) && !(defined(TARGET_OS_IOS) && TARGET_OS_IOS)
std::string getPathOnMACOS(const std::string& suffixPath,
                           const std::string& fileName = {},
                           bool skipDirNewNew = false,
                           bool skipDirNew = false);
#endif

struct CellframeNode
{
    static const std::string PUB_CERT_PATH;
    static const std::string PRIV_CERT_PATH;
    static const std::string NETWORKS_PATH;
    static const std::string NODE_CONFIG_PATH;

    static const std::string WALLETS_DIR;
    static const std::string CONFIG_PATH;
    static const std::string DEFAULT_CA_DIR;
    static const std::string SHARE_CA_DIR;

    static const std::string LOG_FILE;
    static const std::string LOG_PATH;
};

extern const std::string DEFAULT_DATA_PATH;

} // namespace UiSdkDefines

} // namespace Dap

#endif // DAPPATHDEFINES_H
