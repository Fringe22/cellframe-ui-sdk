#ifndef DAPSAVELOGCOMMAND_H
#define DAPSAVELOGCOMMAND_H

#include "DapAbstractCommand.h"

class DapExportLogCommand : public DapAbstractCommand
{
public:
    explicit DapExportLogCommand(const std::string& asServicename);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPSAVELOGCOMMAND_H
