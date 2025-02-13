#include "DapPathDefines.h"
#include <QDir>

namespace Dap
{
namespace UiSdkDefines {

#if defined (Q_OS_MACOS)
QString Dap::getPathOnMACOS(const QString& suffixPath, const QString& fileName, bool skipDirNewNew, bool skipDirNew)
{
#if !defined(Q_OS_MACOS)
    qWarning() << "Fatal Error: not MACOS";
    return "";
#endif

    char * l_username = NULL;
    exec_with_ret(&l_username,"whoami|tr -d '\n'");
    if (!l_username)
    {
        qWarning() << "Fatal Error: Can't obtain username";
        return "";
    }
    QDir dirOld(QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/%2").arg(l_username).arg(suffixPath));
    QDir dirNew(QString("/Applications/CellframeNode.app/Contents/Resources/%1").arg(suffixPath));
    QDir dirNewNew(QString("/Library/Application\ Support/CellframeNode/%1").arg(suffixPath));

    QDir existingDir;
    if(!skipDirNewNew && dirNewNew.exists())
        existingDir = dirNewNew;
    else if (!skipDirNew && dirNew.exists())
        existingDir = dirNew;
    else if (dirOld.exists())
        existingDir = dirOld;

    if (existingDir.exists())
    {
        if (!fileName.isEmpty())
        {
            QFileInfo fileNameToCheck(QString(existingDir.absolutePath() + "/%1").arg(fileName));
            if(fileNameToCheck.exists())
                return existingDir.absolutePath();
            else
                return "";
        }
        else
        {
            return existingDir.absolutePath();
        }
    }
    return "";
}
#elif defined (Q_OS_WIN)

LONG GetDWORDRegKey(HKEY hKey, const std::wstring &strValueName, DWORD &nValue, DWORD nDefaultValue)
{
    nValue = nDefaultValue;
    DWORD dwBufferSize(sizeof(DWORD));
    DWORD nResult(0);
    LONG nError = ::RegQueryValueExW(hKey,
                                     strValueName.c_str(),
                                     0,
                                     NULL,
                                     reinterpret_cast<LPBYTE>(&nResult),
                                     &dwBufferSize);
    if (ERROR_SUCCESS == nError)
    {
        nValue = nResult;
    }
    return nError;
}

LONG GetBoolRegKey(HKEY hKey, const std::wstring &strValueName, bool &bValue, bool bDefaultValue)
{
    DWORD nDefValue((bDefaultValue) ? 1 : 0);
    DWORD nResult(nDefValue);
    LONG nError = GetDWORDRegKey(hKey, strValueName.c_str(), nResult, nDefValue);
    if (ERROR_SUCCESS == nError)
    {
        bValue = (nResult != 0) ? true : false;
    }
    return nError;
}

LONG GetStringRegKey(HKEY hKey, const std::wstring &strValueName, std::wstring &strValue, const std::wstring &strDefaultValue)
{
    strValue = strDefaultValue;
    WCHAR szBuffer[512];
    DWORD dwBufferSize = sizeof(szBuffer);
    ULONG nError;
    nError = RegQueryValueExW(hKey, strValueName.c_str(), 0, NULL, (LPBYTE)szBuffer, &dwBufferSize);
    if (ERROR_SUCCESS == nError)
    {
        strValue = szBuffer;
    }
    return nError;
}

HKEY hKey;
LONG lRes = RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\cellframe-node\\", 0, KEY_READ, &hKey);
std::wstring path;
LONG nErr = GetStringRegKey(hKey, L"Path", path, L"");
std::string stdpath(path.begin(),path.end());

#endif

#if defined(Q_OS_ANDROID)

const QString CellframeNode::WALLETS_DIR = QString("/sdcard/%1-node/var/lib/wallet/").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::CONFIG_PATH = QString("/sdcard/%1-node/etc").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::DEFAULT_CA_DIR = QString("/sdcard/%1-node/var/lib/ca").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::SHARE_CA_DIR = QString("/sdcard/%1-node/share/ca").arg(DAP_BRAND_BASE_LO);

static QAndroidJniObject l_pathObj = QtAndroid::androidContext().callObjectMethod(
    "getExternalFilesDir"
    , "(Ljava/lang/String;)Ljava/io/File;"
    , QAndroidJniObject::fromString(QString("")).object());
const QString DataFolders::HELP_DICT = QString("%1/data/HelpDictionary.bin").arg(l_pathObj.toString());
const QString DataFolders::CMD_HISTORY_PATH = QString("%1/data/cmd_history.txt").arg(l_pathObj.toString());
const QString DataFolders::WALLETS_DIR = QString("%1/data/wallet").arg(l_pathObj.toString());
const QString DataFolders::WALLETS_MIGRATE_DIR = QString("%1/data/wallet/node").arg(l_pathObj.toString());

#elif defined(Q_OS_LINUX)

const QString CellframeNode::PUB_CERT_PATH = QString("/opt/%1-node/share/ca").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::PRIV_CERT_PATH = QString("/opt/%1-node/var/lib/ca").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::NETWORKS_PATH = QString("/opt/%1-node/etc/network/").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::NODE_CONFIG_PATH = QString("/opt/%1-node/bin/%2-node-config").arg(DAP_BRAND_BASE_LO).arg(DAP_BRAND_BASE_LO);

const QString CellframeNode::WALLETS_DIR = QString("/opt/%1-node/var/lib/wallet/").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::CONFIG_PATH = QString("/opt/%1-node/etc").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::DEFAULT_CA_DIR = QString("/opt/%1-node/var/lib/ca").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::SHARE_CA_DIR = QString("/opt/%1-node/share/ca").arg(DAP_BRAND_BASE_LO);

const QString CellframeNode::LOG_FILE = QString("/opt/%1-node/var/log/%2-node.log").arg(DAP_BRAND_BASE_LO).arg(DAP_BRAND_BASE_LO);

const QString DataFolders::DATA_FOLDER_PATH = QString("/opt/%1/data").arg(DAP_BRAND_LO);
const QString DataFolders::DOWNLOAD_PATH = QString("/opt/");
const QString DataFolders::SCRIPT_PATH = QString("/opt/");
const QString DataFolders::TX_JSON_PATH = DataFolders::DATA_FOLDER_PATH;

const QString DataFolders::WALLETS_DIR = QString("%1/wallet").arg(DataFolders::DATA_FOLDER_PATH);
const QString DataFolders::WALLETS_MIGRATE_DIR = QString("%1/node").arg(DataFolders::WALLETS_DIR);
const QString DataFolders::HELP_DICT = QString("%1/HelpDictionary.bin").arg(DataFolders::DATA_FOLDER_PATH);
const QString DataFolders::CMD_HISTORY_PATH = QString("%1/cmd_history.txt").arg(DataFolders::DATA_FOLDER_PATH);
const QString DataFolders::CMD_HISTORY_USER = CMD_HISTORY_PATH;

#elif defined (Q_OS_MACOS)

const QString CellframeNode::PUB_CERT_PATH = QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/share/ca/").arg(getenv("USER"));
const QString CellframeNode::PRIV_CERT_PATH = QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/var/lib/ca/").arg(getenv("USER"));
const QString CellframeNode::NETWORKS_PATH = QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/etc/network/").arg(getenv("USER"));
const QString CellframeNode::NODE_CONFIG_PATH = "/Applications/CellframeNode.app/Contents/MacOS/cellframe-node-config";

const QString CellframeNode::WALLETS_DIR = getPathOnMACOS("var/lib/wallet/", "", true);
const QString CellframeNode::CONFIG_PATH = getPathOnMACOS("etc", "cellframe-node.cfg");
const QString CellframeNode::DEFAULT_CA_DIR = getPathOnMACOS("var/lib/ca");
const QString CellframeNode::SHARE_CA_DIR = getPathOnMACOS("share/ca");

const QString CellframeNode::LOG_FILE = QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/var/log/cellframe-node.log").arg(getenv("USER"));

const QString DataFolders::DATA_FOLDER_PATH = QString("/tmp");
const QString DataFolders::DOWNLOAD_PATH = QString("/Users/%1/Applications/").arg(getenv("USER"));
const QString DataFolders::SCRIPT_PATH = QString("/Users/%1/Applications/").arg(getenv("USER"));
const QString DataFolders::TX_JSON_PATH = DataFolders::DATA_FOLDER_PATH;

const QString DataFolders::WALLETS_DIR = QString("%1/wallet").arg(DATA_FOLDER_PATH);
const QString DataFolders::WALLETS_MIGRATE_DIR = QString("%1/wallet/node").arg(DATA_FOLDER_PATH);

const QString DataFolders::HELP_DICT = QString("%1/wallet").arg(DATA_FOLDER_PATH);
const QString DataFolders::CMD_HISTORY_PATH = QString("%1/cmd_history.txt").arg(DATA_FOLDER_PATH);
const QString DataFolders::CMD_HISTORY_USER = QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/var/data/cmd_history.txt").arg(getenv("USER"));

#elif defined (Q_OS_WIN)

const QString CellframeNode::PUB_CERT_PATH = QDir::toNativeSeparators(QString("%1/cellframe-node/share/ca/").arg(regGetUsrPath()));
const QString CellframeNode::PRIV_CERT_PATH = QDir::toNativeSeparators(QString("%1/cellframe-node/var/lib/ca/").arg(regGetUsrPath()));
const QString CellframeNode::NETWORKS_PATH = QDir::toNativeSeparators(QString("%1/cellframe-node/etc/network/").arg(regGetUsrPath()));
const QString CellframeNode::NODE_CONFIG_PATH = QDir::toNativeSeparators(QString(QString::fromWCharArray(path.c_str()) + "\\cellframe-node-config.exe"));

const QString CellframeNode::WALLETS_DIR = QDir::toNativeSeparators(QString("%1/cellframe-node/var/lib/wallet/").arg(regWGetUsrPath()));
const QString CellframeNode::CONFIG_PATH = QDir::toNativeSeparators(QString("%1/cellframe-node/etc").arg(regWGetUsrPath()));
const QString CellframeNode::DEFAULT_CA_DIR = CellframeNode::WALLETS_DIR;
const QString CellframeNode::SHARE_CA_DIR = CellframeNode::CONFIG_PATH;

const QString CellframeNode::LOG_FILE = QDir::toNativeSeparators(QString("%1/cellframe-node/var/log/cellframe-node.log").arg(regGetUsrPath()));

const QString DataFolders::DATA_FOLDER_PATH = QDir::toNativeSeparators(QString("%1/%2/data/").arg(regWGetUsrPath()).arg(DAP_BRAND));
const QString DataFolders::DOWNLOAD_PATH = DataFolders::DATA_FOLDER_PATH;
const QString DataFolders::SCRIPT_PATH = DataFolders::DATA_FOLDER_PATH;
const QString DataFolders::TX_JSON_PATH = DataFolders::DATA_FOLDER_PATH;

const QString DataFolders::WALLETS_DIR = QDir::toNativeSeparators(QString("%1/%2/data/wallet/").arg(regWGetUsrPath()).arg(DAP_BRAND));
const QString DataFolders::WALLETS_MIGRATE_DIR = QDir::toNativeSeparators(QString("%1/%2/data/wallet/node/").arg(regWGetUsrPath()).arg(DAP_BRAND));

const QString DataFolders::HELP_DICT = QDir::toNativeSeparators(QString("%1/%2/data/HelpDictionary.bin").arg(regWGetUsrPath()).arg(DAP_BRAND));
const QString DataFolders::CMD_HISTORY_PATH = QDir::toNativeSeparators(QString("%1/%2/data/cmd_history.txt").arg(regWGetUsrPath()).arg(DAP_BRAND));
const QString DataFolders::CMD_HISTORY_USER = QDir::toNativeSeparators(QString("%1/%2/data/cmd_history.txt").arg(regGetUsrPath()).arg(DAP_BRAND));

#else

const QString DataFolders::HELP_DICT = "/tmp/HelpDictionary.bin";
const QString DataFolders::CMD_HISTORY_PATH = "/tmp/cmd_history.txt";
const QString WALLETS_DIR = QString();
const QString CONFIG_PATH = QString();
const QString DEFAULT_CA_DIR = QString();
const QString SHARE_CA_DIR = QString();

#endif

}
}
