#include "DapPathDefines.h"
#include <QDir>

namespace Dap {
namespace UiSdkDefines {

#if defined(Q_OS_MACOS)
QString getPathOnMACOS(const QString &suffixPath, const QString &fileName,
                       bool skipDirNewNew, bool skipDirNew) {
#if !defined(Q_OS_MACOS)
  qWarning() << "Fatal Error: not MACOS";
  return "";
#endif

  char *l_username = NULL;
  exec_with_ret(&l_username, "whoami|tr -d '\n'");
  if (!l_username) {
    qWarning() << "Fatal Error: Can't obtain username";
    return "";
  }
  QDir dirOld(
      QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/%2")
          .arg(l_username)
          .arg(suffixPath));
  QDir dirNew(QString("/Applications/CellframeNode.app/Contents/Resources/%1")
                  .arg(suffixPath));
  QDir dirNewNew(QString("/Library/Application\ Support/CellframeNode/%1")
                     .arg(suffixPath));

  QDir existingDir;
  if (!skipDirNewNew && dirNewNew.exists())
    existingDir = dirNewNew;
  else if (!skipDirNew && dirNew.exists())
    existingDir = dirNew;
  else if (dirOld.exists())
    existingDir = dirOld;

  if (existingDir.exists()) {
    if (!fileName.isEmpty()) {
      QFileInfo fileNameToCheck(
          QString(existingDir.absolutePath() + "/%1").arg(fileName));
      if (fileNameToCheck.exists())
        return existingDir.absolutePath();
      else
        return "";
    } else {
      return existingDir.absolutePath();
    }
  }
  return "";
}
#elif defined(Q_OS_IOS)

const QString CellframeNode::NETWORKS_PATH =
    QString("%1/cellframe-node/etc/network")
        .arg(QStandardPaths::writableLocation(
            QStandardPaths::DocumentsLocation));
const QString CellframeNode::WALLETS_DIR =
    QString("%1/cellframe-node/var/lib/wallet/")
        .arg(QStandardPaths::writableLocation(
            QStandardPaths::DocumentsLocation));
const QString CellframeNode::CONFIG_PATH =
    QString("%1/cellframe-node/etc")
        .arg(QStandardPaths::writableLocation(
            QStandardPaths::DocumentsLocation));
const QString CellframeNode::DEFAULT_CA_DIR =
    QString("%1/cellframe-node/var/lib/ca")
        .arg(QStandardPaths::writableLocation(
            QStandardPaths::DocumentsLocation));
const QString CellframeNode::SHARE_CA_DIR =
    QString("%1/cellframe-node/share/ca")
        .arg(QStandardPaths::writableLocation(
            QStandardPaths::DocumentsLocation));
const QString CellframeNode::LOG_FILE =
    QString("%1/cellframe-node/var/log/cellframe-node.log")
        .arg(QStandardPaths::writableLocation(
            QStandardPaths::DocumentsLocation));
const QString CellframeNode::LOG_PATH =
    QString("%1/cellframe-node/var/log")
        .arg(QStandardPaths::writableLocation(
            QStandardPaths::DocumentsLocation));

const QString DEFAULT_DATA_PATH =
    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);

#elif defined(Q_OS_WIN)

LONG GetDWORDRegKey(HKEY hKey, const std::wstring &strValueName, DWORD &nValue,
                    DWORD nDefaultValue) {
  nValue = nDefaultValue;
  DWORD dwBufferSize(sizeof(DWORD));
  DWORD nResult(0);
  LONG nError =
      ::RegQueryValueExW(hKey, strValueName.c_str(), 0, NULL,
                         reinterpret_cast<LPBYTE>(&nResult), &dwBufferSize);
  if (ERROR_SUCCESS == nError) {
    nValue = nResult;
  }
  return nError;
}

LONG GetBoolRegKey(HKEY hKey, const std::wstring &strValueName, bool &bValue,
                   bool bDefaultValue) {
  DWORD nDefValue((bDefaultValue) ? 1 : 0);
  DWORD nResult(nDefValue);
  LONG nError = GetDWORDRegKey(hKey, strValueName.c_str(), nResult, nDefValue);
  if (ERROR_SUCCESS == nError) {
    bValue = (nResult != 0) ? true : false;
  }
  return nError;
}

LONG GetStringRegKey(HKEY hKey, const std::wstring &strValueName,
                     std::wstring &strValue,
                     const std::wstring &strDefaultValue) {
  strValue = strDefaultValue;
  WCHAR szBuffer[512];
  DWORD dwBufferSize = sizeof(szBuffer);
  ULONG nError;
  nError = RegQueryValueExW(hKey, strValueName.c_str(), 0, NULL,
                            (LPBYTE)szBuffer, &dwBufferSize);
  if (ERROR_SUCCESS == nError) {
    strValue = szBuffer;
  }
  return nError;
}

HKEY hKey;
LONG lRes = RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\cellframe-node\\", 0,
                          KEY_READ, &hKey);
std::wstring path;
LONG nErr = GetStringRegKey(hKey, L"Path", path, L"");
std::string stdpath(path.begin(), path.end());

#elif  defined(Q_OS_ANDROID)

const QString CellframeNode::NETWORKS_PATH =
    QString("/sdcard/%1-node/etc/network").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::WALLETS_DIR =
    QString("/sdcard/%1-node/var/lib/wallet/").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::CONFIG_PATH =
    QString("/sdcard/%1-node/etc").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::DEFAULT_CA_DIR =
    QString("/sdcard/%1-node/var/lib/ca").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::SHARE_CA_DIR =
    QString("/sdcard/%1-node/share/ca").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::LOG_FILE =
    QString("/sdcard/%1-node/var/log/%2-node.log")
        .arg(DAP_BRAND_BASE_LO)
        .arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::LOG_PATH =
    QString("/sdcard/%1-node/var/log").arg(DAP_BRAND_BASE_LO);

const QString DEFAULT_DATA_PATH = QString("/tmp"); // TODO

#elif defined(Q_OS_LINUX)

const QString CellframeNode::NETWORKS_PATH =
    QString("/opt/%1-node/etc/network").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::WALLETS_DIR =
    QString("/opt/%1-node/var/lib/wallet/").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::CONFIG_PATH =
    QString("/opt/%1-node/etc").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::DEFAULT_CA_DIR =
    QString("/opt/%1-node/var/lib/ca").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::SHARE_CA_DIR =
    QString("/opt/%1-node/share/ca").arg(DAP_BRAND_BASE_LO);
const QString CellframeNode::LOG_FILE =
    QString("/opt/%1-node/var/log/%2-node.log")
        .arg(DAP_BRAND_BASE_LO, DAP_BRAND_BASE_LO);
const QString CellframeNode::LOG_PATH =
    QString("/opt/%1-node/var/log").arg(DAP_BRAND_BASE_LO);

const QString DEFAULT_DATA_PATH = QString("/tmp");

#elif defined(Q_OS_MACOS)

const QString CellframeNode::NETWORKS_PATH = getPathOnMACOS("etc/network");
const QString CellframeNode::WALLETS_DIR =
    getPathOnMACOS("var/lib/wallet/", "", true);
const QString CellframeNode::CONFIG_PATH =
    getPathOnMACOS("etc", "cellframe-node.cfg");
const QString CellframeNode::DEFAULT_CA_DIR = getPathOnMACOS("var/lib/ca");
const QString CellframeNode::SHARE_CA_DIR = getPathOnMACOS("share/ca");
const QString CellframeNode::LOG_FILE =
    getPathOnMACOS("var/log", "cellframe-node.log");
const QString CellframeNode::LOG_PATH = getPathOnMACOS("var/log");

const QString DEFAULT_DATA_PATH = QString("/tmp");

#elif defined(Q_OS_WIN)

const QString CellframeNode::NETWORKS_PATH = QDir::toNativeSeparators(
    QString("%1/cellframe-node/etc/network").arg(regGetUsrPath()));
const QString CellframeNode::WALLETS_DIR = QDir::toNativeSeparators(
    QString("%1/cellframe-node/var/lib/wallet/").arg(regWGetUsrPath()));
const QString CellframeNode::CONFIG_PATH = QDir::toNativeSeparators(
    QString("%1/cellframe-node/etc").arg(regWGetUsrPath()));
const QString CellframeNode::DEFAULT_CA_DIR = QDir::toNativeSeparators(
    QString("%1/cellframe-node/var/lib/ca").arg(regGetUsrPath()));
const QString CellframeNode::SHARE_CA_DIR = QDir::toNativeSeparators(
    QString("%1/cellframe-node/share/ca").arg(regGetUsrPath()));
const QString CellframeNode::LOG_FILE = QDir::toNativeSeparators(
    QString("%1/cellframe-node/var/log/cellframe-node.log")
        .arg(regGetUsrPath()));
const QString CellframeNode::LOG_PATH = QDir::toNativeSeparators(
    QString("%1/cellframe-node/var/log").arg(regGetUsrPath()));

const QString DEFAULT_DATA_PATH =
    QDir::toNativeSeparators(QString("%1/").arg(regWGetUsrPath()));

#else

const QString CellframeNode::NETWORKS_PATH = QString("");
const QString CellframeNode::WALLETS_DIR = QString("");
const QString CellframeNode::CONFIG_PATH = QString("");
const QString CellframeNode::DEFAULT_CA_DIR = QString("");
const QString CellframeNode::SHARE_CA_DIR = QString("");
const QString CellframeNode::LOG_FILE = QString("");
const QString CellframeNode::LOG_PATH = QString("");

const QString DEFAULT_DATA_PATH = QString("/tmp");

#endif

} // namespace UiSdkDefines
} // namespace Dap
