#ifndef DAPPATHDEFINES_H
#define DAPPATHDEFINES_H

#include <QStandardPaths>
#include <QDebug>

#include "dap_common.h"

QString getPathOnMACOS(const QString& suffixPath, const QString& fileName = "", bool skipDirNewNew = false);

#ifdef WIN32
#include <windows.h>
#endif

#ifdef Q_OS_WIN
#include "registry.h"

LONG GetDWORDRegKey(HKEY hKey, const std::wstring &strValueName, DWORD &nValue, DWORD nDefaultValue);
LONG GetBoolRegKey(HKEY hKey, const std::wstring &strValueName, bool &bValue, bool bDefaultValue);
LONG GetStringRegKey(HKEY hKey, const std::wstring &strValueName, std::wstring &strValue, const std::wstring &strDefaultValue);

#define PRIV_CERT_PATH QString("%1/cellframe-node/var/lib/ca/").arg(regGetUsrPath())
#define PUB_CERT_PATH QString("%1/cellframe-node/share/ca/").arg(regGetUsrPath())
#define NETWORKS_PATH QString("%1/cellframe-node/etc/network/").arg(regGetUsrPath())

#define DATA_FOLDER_PATH QString("%1/data/").arg(DAP_BRAND)
#define USER_PATH QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "\\" + DATA_FOLDER_PATH

#define DOWNLOAD_PATH QString("C:/Users/Public/Documents/%1/data/").arg(DAP_BRAND)
#define SCRIPT_PATH QString("C:/Users/Public/Documents/%1/data/").arg(DAP_BRAND)

//HKLM "Software\${APP_NAME}" "Path"
HKEY hKey;
LONG lRes = RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\cellframe-node\\", 0, KEY_READ, &hKey);
bool bExistsAndSuccess (lRes == ERROR_SUCCESS);
bool bDoesNotExistsSpecifically (lRes == ERROR_FILE_NOT_FOUND);
std::wstring path;
GetStringRegKey(hKey, L"Path", path, L"");
std::string stdpath(path.begin(),path.end());
#define NODE_CONFIG_PATH QString(QString::fromWCharArray(path.c_str()) + "/cellframe-node-config.exe")

#define PUBLIC_DOCS QString("%1").arg(regWGetUsrPath())
#define TX_JSON_PATH QString("%1/%2/data/").arg(PUBLIC_DOCS).arg(DAP_BRAND)
#endif

#ifdef Q_OS_MAC
#include <sys/stat.h>
#define PUB_CERT_PATH QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/share/ca/").arg(getenv("USER"))
#define PRIV_CERT_PATH QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/var/lib/ca/").arg(getenv("USER"))
#define NETWORKS_PATH QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/etc/network/").arg(getenv("USER"))

#define USER_PATH QString("/tmp")

#define DOWNLOAD_PATH QString("/Users/%1/Applications/").arg(getenv("USER"))
#define SCRIPT_PATH QString("/Users/%1/Applications/").arg(getenv("USER"))

#define NODE_CONFIG_PATH "/Applications/CellframeNode.app/Contents/MacOS/cellframe-node-config"

#define TX_JSON_PATH USER_PATH
#endif

#ifdef Q_OS_LINUX
#include <sys/stat.h>
#define PUB_CERT_PATH QString("/opt/cellframe-node/share/ca")
#define PRIV_CERT_PATH QString("/opt/cellframe-node/var/lib/ca")
#define NETWORKS_PATH QString("/opt/cellframe-node/etc/network/")

#define DATA_FOLDER_PATH QString("%1/data").arg(DAP_BRAND_LO)
#define USER_PATH QString("/opt/") + DATA_FOLDER_PATH

#define DOWNLOAD_PATH QString("/opt/")
#define SCRIPT_PATH QString("/opt/")

#define NODE_CONFIG_PATH "/opt/cellframe-node/bin/cellframe-node-config"

#define TX_JSON_PATH USER_PATH
#endif



#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)

//#define HELP_DICT QString("/opt/%1/data/HelpDictionary.bin").arg(QString(DAP_BRAND).toLower())
#define HELP_DICT QString("%1/HelpDictionary.bin").arg(QString(USER_PATH))
#define CMD_HISTORY_PATH QString("%1/cmd_history.txt").arg(QString(USER_PATH))

#define WALLETS_DIR QString("/opt/%1-node/var/lib/wallet/").arg(DAP_BRAND_BASE_LO)
#define CONFIG_PATH QString("/opt/%1-node/etc").arg(DAP_BRAND_BASE_LO)

#define DEFAULT_CA_DIR QString("/opt/%1-node/var/lib/ca").arg(DAP_BRAND_BASE_LO)
#define SHARE_CA_DIR QString("/opt/%1-node/share/ca").arg(DAP_BRAND_BASE_LO)

#elif defined (Q_OS_MACOS)

#define HELP_DICT QString("%1/HelpDictionary.bin").arg(QString(USER_PATH))
#define CMD_HISTORY_PATH QString("/tmp/cmd_history.txt")

#define WALLETS_DIR getPathOnMACOS("var/lib/wallet", "", true)
#define CONFIG_PATH getPathOnMACOS("etc", "cellframe-node.cfg")

#define DEFAULT_CA_DIR getPathOnMACOS("var/lib/ca")
#define SHARE_CA_DIR getPathOnMACOS("share/ca")

#elif defined (Q_OS_WIN)

#define HELP_DICT QString("%1/%2/HelpDictionary.bin").arg(PUBLIC_DOCS).arg(DATA_FOLDER_PATH)
#define CMD_HISTORY_PATH QString("%1/%2/data/cmd_history.txt").arg(PUBLIC_DOCS).arg(DAP_BRAND)

#define WALLETS_DIR QString("%1\\cellframe-node\\var\\lib\\wallet\\").arg(PUBLIC_DOCS);
#define CONFIG_PATH QString("%1/cellframe-node/etc").arg(PUBLIC_DOCS)

#define DEFAULT_CA_DIR QString("%1/cellframe-node/var/lib/ca").arg(PUBLIC_DOCS)
#define SHARE_CA_DIR QString("%1/cellframe-node/share/ca").arg(PUBLIC_DOCS)

#elif defined (Q_OS_ANDROID)

static QAndroidJniObject l_pathObj = QtAndroid::androidContext().callObjectMethod(
    "getExternalFilesDir"
    , "(Ljava/lang/String;)Ljava/io/File;"
    , QAndroidJniObject::fromString(QString("")).object());
#define HELP_DICT QString("%1/data/HelpDictionary.bin").arg(l_pathObj.toString())
#define CMD_HISTORY_PATH QString("%1/data/cmd_history.txt").arg(l_pathObj.toString())

#define WALLETS_DIR QString("/sdcard/cellframe-node/var/lib/wallet/")
#define CONFIG_PATH QString("/sdcard/cellframe-node/etc")

#define DEFAULT_CA_DIR QString("/sdcard/cellframe-node/var/lib/ca")
#define SHARE_CA_DIR QString("/sdcard/cellframe-node/share/ca")

#else
#define HELP_DICT "/tmp/HelpDictionary.bin"
#define CMD_HISTORY_PATH "/tmp/cmd_history.txt"
#define WALLETS_DIR QString()
#define CONFIG_PATH QString()
#define DEFAULT_CA_DIR QString()
#define SHARE_CA_DIR QString()
#endif

#endif // DAPPATHDEFINES_H
