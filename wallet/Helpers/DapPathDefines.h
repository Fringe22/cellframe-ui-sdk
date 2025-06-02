#ifndef DAPPATHDEFINES_H
#define DAPPATHDEFINES_H

#include <QDebug>
#include <QStandardPaths>
#include <QString>

#include "dap_common.h"

#ifdef Q_OS_WIN
#include "registry.h"
#endif

namespace Dap {

namespace UiSdkDefines {

#if defined(Q_OS_MACOS)
QString getPathOnMACOS(const QString &suffixPath, const QString &fileName = "",
                       bool skipDirNewNew = false, bool skipDirNew = false);
#endif

struct CellframeNode {
  static const QString PUB_CERT_PATH;
  static const QString PRIV_CERT_PATH;
  static const QString NETWORKS_PATH;
  static const QString NODE_CONFIG_PATH;

  static const QString WALLETS_DIR;
  static const QString CONFIG_PATH;
  static const QString DEFAULT_CA_DIR;
  static const QString SHARE_CA_DIR;

  static const QString LOG_FILE;
  static const QString LOG_PATH;
};

extern const QString DEFAULT_DATA_PATH;
} // namespace UiSdkDefines

} // namespace Dap

#endif // DAPPATHDEFINES_H
