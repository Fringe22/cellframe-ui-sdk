#include "CellframeNodeConfig.h"
#ifdef Q_OS_WIN
#include "registry.h"
#endif

//#if defined (Q_OS_MACOS)
#include "dap_common.h"
//#endif

#include "DapPathDefines.h"

#include <QDebug>

CellframeNodeConfig::CellframeNodeConfig(QObject *parent) : QObject(parent)
{

}


CellframeNodeConfig *CellframeNodeConfig::instance(const QString &cfgPath)
{
    static CellframeNodeConfig _instance;
    if (!cfgPath.isEmpty())
        _instance.parseConfig(cfgPath);
    return &_instance;
}


QString CellframeNodeConfig::getDefaultCADir()
{
    qDebug() << "CellframeNodeConfig::getDefaultCADir";

    return Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR;
}

QString CellframeNodeConfig::getShareCADir()
{
    qDebug() << "CellframeNodeConfig::getShareCADir";

    return Dap::UiSdkDefines::CellframeNode::SHARE_CA_DIR;
}

bool CellframeNodeConfig::parseConfig(const QString &cfgPath)
{
    Q_UNUSED(cfgPath);
    //dap_config_open
    return true;
}





