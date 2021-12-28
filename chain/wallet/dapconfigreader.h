#ifndef DAPCONFIGREADER_H
#define DAPCONFIGREADER_H

#include <QString>

#include "dap_config.h"

class DapConfigReader
{
public:
    DapConfigReader();

    bool getItemBool(const char * a_section_path, const char * a_item_name, bool a_default);

private:
    QString getConfigPath();

    dap_config_t * config;
};

#endif // DAPCONFIGREADER_H
