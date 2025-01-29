#ifndef DAPPATHDEFINES_H
#define DAPPATHDEFINES_H

#include <QStandardPaths>
#include <QDebug>
#include <QString>

#include "dap_common.h"

namespace Dap
{

namespace UiSdkDefines
{

struct CellframeNode
{
static const QString PUB_CERT_PATH;
static const QString PRIV_CERT_PATH;
static const QString NETWORKS_PATH;
static const QString NODE_CONFIG_PATH;

static const QString WALLETS_DIR;
static const QString CONFIG_PATH;
static const QString DEFAULT_CA_DIR;
static const QString SHARE_CA_DIR;
};

struct DataFolders
{
static const QString DATA_FOLDER_PATH;
static const QString DOWNLOAD_PATH;
static const QString SCRIPT_PATH;
static const QString TX_JSON_PATH;

static const QString HELP_DICT;
static const QString CMD_HISTORY_PATH;

};

}

}





#endif // DAPPATHDEFINES_H
