#include "DapPathDefines.h"

#include <sys/stat.h>
#include <string>
#include <cstdlib>

#ifdef __APPLE__
#include <TargetConditionals.h>
#endif

#ifdef _WIN32
#include <windows.h>
#include <algorithm>
#endif

#ifndef DAP_BRAND_BASE_LO
#define DAP_BRAND_BASE_LO "cellframe"
#endif

namespace Dap {
namespace UiSdkDefines {

static const std::string NODE_BASE        = "cellframe-node";
static const std::string ETC_NET          = "etc/network";
static const std::string ETC_DIR          = "etc";
static const std::string VAR_WALLET       = "var/lib/wallet/";
static const std::string VAR_CA           = "var/lib/ca";
static const std::string SHARE_CA         = "share/ca";
static const std::string VAR_LOG          = "var/log";
static const std::string LOG_FILE_NAME    = "cellframe-node.log";
static const std::string CONFIG_FILE_NAME = "cellframe-node.cfg";

static bool dirExists(const std::string& path)
{
    struct stat st;
    return stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}

static bool fileExists(const std::string& path)
{
    struct stat st;
    return stat(path.c_str(), &st) == 0;
}

static std::string buildPath(const std::string& base, const std::string& subPath)
{
    return base + "/" + NODE_BASE + "/" + subPath;
}

static std::string buildBrandPath(const std::string& base, const std::string& subPath)
{
    return base + "/" DAP_BRAND_BASE_LO "-node/" + subPath;
}

#if defined(__APPLE__) && !(defined(TARGET_OS_IOS) && TARGET_OS_IOS)

#include <unistd.h>
#include <pwd.h>

std::string getPathOnMACOS(const std::string& suffixPath,
                           const std::string& fileName,
                           bool skipDirNewNew,
                           bool skipDirNew)
{
    struct passwd* pw = getpwuid(getuid());
    std::string username;
    if(pw && pw->pw_name)
        username = pw->pw_name;

    std::string dirOld;
    if(!username.empty())
        dirOld = "/Users/" + username + "/Applications/Cellframe.app/Contents/Resources/" + suffixPath;
    std::string dirNew = "/Applications/CellframeNode.app/Contents/Resources/" + suffixPath;
    std::string dirNewNew = "/Library/Application Support/CellframeNode/" + suffixPath;

    std::string existingDir;
    if(!skipDirNewNew && dirExists(dirNewNew))
        existingDir = dirNewNew;
    else if(!skipDirNew && dirExists(dirNew))
        existingDir = dirNew;
    else if(!dirOld.empty() && dirExists(dirOld))
        existingDir = dirOld;

    if(!existingDir.empty())
    {
        if(!fileName.empty())
        {
            std::string filePath = existingDir + "/" + fileName;
            if(fileExists(filePath))
                return existingDir;
            else
                return {};
        }
        return existingDir;
    }
    return {};
}

// macOS paths
const std::string CellframeNode::PUB_CERT_PATH    = getPathOnMACOS(SHARE_CA);
const std::string CellframeNode::PRIV_CERT_PATH   = getPathOnMACOS(VAR_CA);
const std::string CellframeNode::NETWORKS_PATH    = getPathOnMACOS(ETC_NET);
const std::string CellframeNode::NODE_CONFIG_PATH = getPathOnMACOS(ETC_DIR, CONFIG_FILE_NAME);
const std::string CellframeNode::WALLETS_DIR      = getPathOnMACOS(VAR_WALLET, {}, true);
const std::string CellframeNode::CONFIG_PATH      = getPathOnMACOS(ETC_DIR, CONFIG_FILE_NAME);
const std::string CellframeNode::DEFAULT_CA_DIR   = getPathOnMACOS(VAR_CA);
const std::string CellframeNode::SHARE_CA_DIR     = getPathOnMACOS(SHARE_CA);
const std::string CellframeNode::LOG_FILE         = getPathOnMACOS(VAR_LOG, LOG_FILE_NAME);
const std::string CellframeNode::LOG_PATH         = getPathOnMACOS(VAR_LOG);

const std::string DEFAULT_DATA_PATH = "/tmp";

#elif defined(__APPLE__) && TARGET_OS_IOS

static std::string getIosDocumentsDir()
{
    const char* home = getenv("HOME");
    if(home)
        return std::string(home) + "/Documents";
    return {};
}

const std::string CellframeNode::PUB_CERT_PATH    = buildPath(getIosDocumentsDir(), SHARE_CA);
const std::string CellframeNode::PRIV_CERT_PATH   = buildPath(getIosDocumentsDir(), VAR_CA);
const std::string CellframeNode::NETWORKS_PATH    = buildPath(getIosDocumentsDir(), ETC_NET);
const std::string CellframeNode::NODE_CONFIG_PATH = buildPath(getIosDocumentsDir(), ETC_DIR + "/" + CONFIG_FILE_NAME);
const std::string CellframeNode::WALLETS_DIR      = buildPath(getIosDocumentsDir(), VAR_WALLET);
const std::string CellframeNode::CONFIG_PATH      = buildPath(getIosDocumentsDir(), ETC_DIR);
const std::string CellframeNode::DEFAULT_CA_DIR   = buildPath(getIosDocumentsDir(), VAR_CA);
const std::string CellframeNode::SHARE_CA_DIR     = buildPath(getIosDocumentsDir(), SHARE_CA);
const std::string CellframeNode::LOG_FILE         = buildPath(getIosDocumentsDir(), VAR_LOG + "/" + LOG_FILE_NAME);
const std::string CellframeNode::LOG_PATH         = buildPath(getIosDocumentsDir(), VAR_LOG);

const std::string DEFAULT_DATA_PATH = getIosDocumentsDir();

#elif defined(_WIN32)

static std::string toNativeSeparators(std::string path)
{
    std::replace(path.begin(), path.end(), '/', '\\');
    return path;
}

const std::string CellframeNode::PUB_CERT_PATH    = toNativeSeparators(buildPath(regGetUsrPath(), SHARE_CA));
const std::string CellframeNode::PRIV_CERT_PATH   = toNativeSeparators(buildPath(regGetUsrPath(), VAR_CA));
const std::string CellframeNode::NETWORKS_PATH    = toNativeSeparators(buildPath(regGetUsrPath(), ETC_NET));
const std::string CellframeNode::NODE_CONFIG_PATH = toNativeSeparators(buildPath(regGetUsrPath(), ETC_DIR + "/" + CONFIG_FILE_NAME));
const std::string CellframeNode::WALLETS_DIR      = toNativeSeparators(buildPath(regGetUsrPath(), VAR_WALLET));
const std::string CellframeNode::CONFIG_PATH      = toNativeSeparators(buildPath(regGetUsrPath(), ETC_DIR));
const std::string CellframeNode::DEFAULT_CA_DIR   = toNativeSeparators(buildPath(regGetUsrPath(), VAR_CA));
const std::string CellframeNode::SHARE_CA_DIR     = toNativeSeparators(buildPath(regGetUsrPath(), SHARE_CA));
const std::string CellframeNode::LOG_FILE         = toNativeSeparators(buildPath(regGetUsrPath(), VAR_LOG + "/" + LOG_FILE_NAME));
const std::string CellframeNode::LOG_PATH         = toNativeSeparators(buildPath(regGetUsrPath(), VAR_LOG));

const std::string DEFAULT_DATA_PATH = toNativeSeparators(std::string(regGetUsrPath()) + "/");

#elif defined(__ANDROID__)

const std::string CellframeNode::PUB_CERT_PATH    = buildBrandPath("/sdcard", SHARE_CA);
const std::string CellframeNode::PRIV_CERT_PATH   = buildBrandPath("/sdcard", VAR_CA);
const std::string CellframeNode::NETWORKS_PATH    = buildBrandPath("/sdcard", ETC_NET);
const std::string CellframeNode::NODE_CONFIG_PATH = buildBrandPath("/sdcard", ETC_DIR + "/" DAP_BRAND_BASE_LO "-node.cfg");
const std::string CellframeNode::WALLETS_DIR      = buildBrandPath("/sdcard", VAR_WALLET);
const std::string CellframeNode::CONFIG_PATH      = buildBrandPath("/sdcard", ETC_DIR);
const std::string CellframeNode::DEFAULT_CA_DIR   = buildBrandPath("/sdcard", VAR_CA);
const std::string CellframeNode::SHARE_CA_DIR     = buildBrandPath("/sdcard", SHARE_CA);
const std::string CellframeNode::LOG_FILE         = buildBrandPath("/sdcard", VAR_LOG + "/" DAP_BRAND_BASE_LO "-node.log");
const std::string CellframeNode::LOG_PATH         = buildBrandPath("/sdcard", VAR_LOG);

const std::string DEFAULT_DATA_PATH = "/tmp";

#elif defined(__linux__)

const std::string CellframeNode::PUB_CERT_PATH    = buildBrandPath("/opt", SHARE_CA);
const std::string CellframeNode::PRIV_CERT_PATH   = buildBrandPath("/opt", VAR_CA);
const std::string CellframeNode::NETWORKS_PATH    = buildBrandPath("/opt", ETC_NET);
const std::string CellframeNode::NODE_CONFIG_PATH = buildBrandPath("/opt", ETC_DIR + "/" DAP_BRAND_BASE_LO "-node.cfg");
const std::string CellframeNode::WALLETS_DIR      = buildBrandPath("/opt", VAR_WALLET);
const std::string CellframeNode::CONFIG_PATH      = buildBrandPath("/opt", ETC_DIR);
const std::string CellframeNode::DEFAULT_CA_DIR   = buildBrandPath("/opt", VAR_CA);
const std::string CellframeNode::SHARE_CA_DIR     = buildBrandPath("/opt", SHARE_CA);
const std::string CellframeNode::LOG_FILE         = buildBrandPath("/opt", VAR_LOG + "/" DAP_BRAND_BASE_LO "-node.log");
const std::string CellframeNode::LOG_PATH         = buildBrandPath("/opt", VAR_LOG);

const std::string DEFAULT_DATA_PATH = "/tmp";

#else

const std::string CellframeNode::PUB_CERT_PATH;
const std::string CellframeNode::PRIV_CERT_PATH;
const std::string CellframeNode::NETWORKS_PATH;
const std::string CellframeNode::NODE_CONFIG_PATH;
const std::string CellframeNode::WALLETS_DIR;
const std::string CellframeNode::CONFIG_PATH;
const std::string CellframeNode::DEFAULT_CA_DIR;
const std::string CellframeNode::SHARE_CA_DIR;
const std::string CellframeNode::LOG_FILE;
const std::string CellframeNode::LOG_PATH;

const std::string DEFAULT_DATA_PATH = "/tmp";

#endif

} // namespace UiSdkDefines
} // namespace Dap
