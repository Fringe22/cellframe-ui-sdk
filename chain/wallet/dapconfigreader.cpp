#include "dapconfigreader.h"

#include <QDebug>

#include "DapPathDefines.h"

#if defined (Q_OS_MACOS)
#include "dap_common.h"
#endif

#ifdef Q_OS_WIN
#include "registry.h"
#endif

DapConfigReader::DapConfigReader() : config(NULL)
{
    QString config_path = getConfigPath();
    if (!dap_config_init(config_path.toLocal8Bit()))
    {
        config = dap_config_open("cellframe-node");
        if (config == NULL)
            qDebug() << "Error in dap_config_open!";
        else
            status = true;
    }
    else
        qDebug() << "Error in dap_config_init!" << config_path;
}

bool DapConfigReader::getConfigStatus()
{
    return status;
}

bool DapConfigReader::getItemBool(const char *a_section_path, const char *a_item_name, bool a_default)
{
    if (config != NULL)
        return dap_config_get_item_bool_default(
                    config, a_section_path, a_item_name, a_default);
    else
        return a_default;
}

QString DapConfigReader::getItemString(const char *a_section_path, const char *a_item_name, const char * a_default)
{
    if (config != NULL)
        return QString::fromLatin1(dap_config_get_item_str_default(
                    config, a_section_path, a_item_name, a_default));
    else
        return a_default;
}

int DapConfigReader::getItemInt(const char *a_section_path, const char *a_item_name, int a_default)
{
    if (config != NULL)
        return dap_config_get_item_int32_default(
                    config, a_section_path, a_item_name, a_default);
    else
        return a_default;
}

QString DapConfigReader::getConfigPath()
{
    return Dap::UiSdkDefines::CellframeNode::CONFIG_PATH;
}
