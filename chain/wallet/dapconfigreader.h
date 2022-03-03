#ifndef DAPCONFIGREADER_H
#define DAPCONFIGREADER_H

#include <QString>

#include "dap_config.h"

class DapConfigReader
{
public:
    DapConfigReader();

    bool getItemBool(const char * a_section_path, const char * a_item_name, bool a_default);
    QString getItemString(const char * a_section_path, const char * a_item_name,  const char * a_default);
    int getItemInt(const char * a_section_path, const char * a_item_name, int a_default);

private:
    QString getConfigPath();

    dap_config_t * config;
};

#endif // DAPCONFIGREADER_H
