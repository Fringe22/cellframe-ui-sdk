#include "DapPathDefines.h"
#include <QDir>
#include <QStandardPaths>
#include <QString>

#ifdef Q_OS_WIN
#include "registry.h"
#include <windows.h>
#endif

namespace Dap {
namespace UiSdkDefines {

// Helper constants
static const QString NODE_BASE        = "cellframe-node";
static const QString ETC_NET          = "etc/network";
static const QString ETC_DIR          = "etc";
static const QString VAR_WALLET       = "var/lib/wallet/";
static const QString VAR_CA           = "var/lib/ca";
static const QString SHARE_CA         = "share/ca";
static const QString VAR_LOG          = "var/log";
static const QString LOG_FILE_NAME    = "cellframe-node.log";
static const QString CONFIG_FILE_NAME = "cellframe-node.cfg";

// Helper function for path building
static QString buildPath(const QString &base, const QString &subPath) {
  return QString("%1/%2/%3").arg(base, NODE_BASE, subPath);
}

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
  QDir dirNewNew(
      QString("/Library/Application Support/CellframeNode/%1").arg(suffixPath));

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

// macOS paths
const QString CellframeNode::PUB_CERT_PATH    = getPathOnMACOS(SHARE_CA);
const QString CellframeNode::PRIV_CERT_PATH   = getPathOnMACOS(VAR_CA);
const QString CellframeNode::NETWORKS_PATH    = getPathOnMACOS(ETC_NET);
const QString CellframeNode::NODE_CONFIG_PATH = getPathOnMACOS(ETC_DIR, CONFIG_FILE_NAME);
const QString CellframeNode::WALLETS_DIR      = getPathOnMACOS(VAR_WALLET, "", true);
const QString CellframeNode::CONFIG_PATH      = getPathOnMACOS(ETC_DIR, CONFIG_FILE_NAME);
const QString CellframeNode::DEFAULT_CA_DIR   = getPathOnMACOS(VAR_CA);
const QString CellframeNode::SHARE_CA_DIR     = getPathOnMACOS(SHARE_CA);
const QString CellframeNode::LOG_FILE         = getPathOnMACOS(VAR_LOG, LOG_FILE_NAME);
const QString CellframeNode::LOG_PATH         = getPathOnMACOS(VAR_LOG);

const QString DEFAULT_DATA_PATH = QString("/tmp");

#elif defined(Q_OS_IOS)

// iOS paths with Documents location
const QString CellframeNode::PUB_CERT_PATH    = buildPath(
    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
    SHARE_CA);
const QString CellframeNode::PRIV_CERT_PATH   = buildPath(
    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
    VAR_CA);
const QString CellframeNode::NETWORKS_PATH    = buildPath(
    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
    ETC_NET);
const QString CellframeNode::NODE_CONFIG_PATH = buildPath(
    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
    QString("%1/%2").arg(ETC_DIR, CONFIG_FILE_NAME));
const QString CellframeNode::WALLETS_DIR      = buildPath(
    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
    VAR_WALLET);
const QString CellframeNode::CONFIG_PATH      = buildPath(
    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
    ETC_DIR);
const QString CellframeNode::DEFAULT_CA_DIR   = buildPath(
    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
    VAR_CA);
const QString CellframeNode::SHARE_CA_DIR     = buildPath(
    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
    SHARE_CA);
const QString CellframeNode::LOG_FILE         = buildPath(
    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
    QString("%1/%2").arg(VAR_LOG, LOG_FILE_NAME));
const QString CellframeNode::LOG_PATH         = buildPath(
    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
    VAR_LOG);

const QString DEFAULT_DATA_PATH =
    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);

#elif defined(Q_OS_WIN)

// Windows paths with registry
const QString CellframeNode::PUB_CERT_PATH    = QDir::toNativeSeparators(
    buildPath(QString::fromLocal8Bit(regGetUsrPath()), SHARE_CA));
const QString CellframeNode::PRIV_CERT_PATH   = QDir::toNativeSeparators(
    buildPath(QString::fromLocal8Bit(regGetUsrPath()), VAR_CA));
const QString CellframeNode::NETWORKS_PATH    = QDir::toNativeSeparators(
    buildPath(QString::fromLocal8Bit(regGetUsrPath()), ETC_NET));
const QString CellframeNode::NODE_CONFIG_PATH = QDir::toNativeSeparators(
    buildPath(QString::fromLocal8Bit(regGetUsrPath()), QString("%1/%2").arg(ETC_DIR, CONFIG_FILE_NAME)));
const QString CellframeNode::WALLETS_DIR      = QDir::toNativeSeparators(
    buildPath(QString::fromWCharArray(regWGetUsrPath()), VAR_WALLET));
const QString CellframeNode::CONFIG_PATH      = QDir::toNativeSeparators(
    buildPath(QString::fromWCharArray(regWGetUsrPath()), ETC_DIR));
const QString CellframeNode::DEFAULT_CA_DIR   = QDir::toNativeSeparators(
    buildPath(QString::fromLocal8Bit(regGetUsrPath()), VAR_CA));
const QString CellframeNode::SHARE_CA_DIR     = QDir::toNativeSeparators(
    buildPath(QString::fromLocal8Bit(regGetUsrPath()), SHARE_CA));
const QString CellframeNode::LOG_FILE         = QDir::toNativeSeparators(
    buildPath(QString::fromLocal8Bit(regGetUsrPath()), QString("%1/%2").arg(VAR_LOG, LOG_FILE_NAME)));
const QString CellframeNode::LOG_PATH         = QDir::toNativeSeparators(
    buildPath(QString::fromLocal8Bit(regGetUsrPath()), VAR_LOG));

const QString DEFAULT_DATA_PATH = QDir::toNativeSeparators(
    QString("%1/").arg(QString::fromWCharArray(regWGetUsrPath())));

#elif defined(Q_OS_ANDROID)

// Android paths
const QString CellframeNode::PUB_CERT_PATH     = buildPath("/sdcard", SHARE_CA)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::PRIV_CERT_PATH    = buildPath("/sdcard", VAR_CA)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::NETWORKS_PATH     = buildPath("/sdcard", ETC_NET)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::NODE_CONFIG_PATH  = buildPath("/sdcard", QString("%1/%2-node.cfg").arg(ETC_DIR).arg(DAP_BRAND_BASE_LO))
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::WALLETS_DIR       = buildPath("/sdcard", VAR_WALLET)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::CONFIG_PATH       = buildPath("/sdcard", ETC_DIR)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::DEFAULT_CA_DIR    = buildPath("/sdcard", VAR_CA)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::SHARE_CA_DIR      = buildPath("/sdcard", SHARE_CA)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::LOG_FILE          = buildPath("/sdcard", QString("%1/%2-node.log").arg(VAR_LOG).arg(DAP_BRAND_BASE_LO))
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::LOG_PATH          = buildPath("/sdcard", VAR_LOG)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));

const QString DEFAULT_DATA_PATH = QString("/tmp");

#elif defined(Q_OS_LINUX)

// Linux paths
const QString CellframeNode::PUB_CERT_PATH    = buildPath("/opt", SHARE_CA)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::PRIV_CERT_PATH   = buildPath("/opt", VAR_CA)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::NETWORKS_PATH    = buildPath("/opt", ETC_NET)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::NODE_CONFIG_PATH = buildPath("/opt", QString("%1/%2-node.cfg").arg(ETC_DIR).arg(DAP_BRAND_BASE_LO))
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::WALLETS_DIR      = buildPath("/opt", VAR_WALLET)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::CONFIG_PATH      = buildPath("/opt", ETC_DIR)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::DEFAULT_CA_DIR   = buildPath("/opt", VAR_CA)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::SHARE_CA_DIR     = buildPath("/opt", SHARE_CA)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::LOG_FILE         = buildPath("/opt", QString("%1/%2-node.log").arg(VAR_LOG, DAP_BRAND_BASE_LO))
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));
const QString CellframeNode::LOG_PATH         = buildPath("/opt", VAR_LOG)
        .replace("cellframe-node", QString("%1-node").arg(DAP_BRAND_BASE_LO));

const QString DEFAULT_DATA_PATH = QString("/tmp");

#else

// Default empty paths
const QString CellframeNode::PUB_CERT_PATH    = QString("");
const QString CellframeNode::PRIV_CERT_PATH   = QString("");
const QString CellframeNode::NETWORKS_PATH    = QString("");
const QString CellframeNode::NODE_CONFIG_PATH = QString("");
const QString CellframeNode::WALLETS_DIR      = QString("");
const QString CellframeNode::CONFIG_PATH      = QString("");
const QString CellframeNode::DEFAULT_CA_DIR   = QString("");
const QString CellframeNode::SHARE_CA_DIR     = QString("");
const QString CellframeNode::LOG_FILE         = QString("");
const QString CellframeNode::LOG_PATH         = QString("");

const QString DEFAULT_DATA_PATH = QString("/tmp");

#endif

} // namespace UiSdkDefines
} // namespace Dap
