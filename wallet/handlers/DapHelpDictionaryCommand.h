#pragma once

#include "DapAbstractCommand.h"

class DapHelpDictionaryRequest;

class DapHelpDictionaryCommand : public DapAbstractCommand
{
public:
    explicit DapHelpDictionaryCommand(const std::string& asServicename);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    std::string nodeText(DapHelpDictionaryRequest& request, const std::string& cmd);
    std::map<std::string, std::string> fetchHelpData(DapHelpDictionaryRequest& request);
};
