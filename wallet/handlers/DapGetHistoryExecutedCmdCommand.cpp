#include "DapGetHistoryExecutedCmdCommand.h"
#include "Factory/CommandRegistration.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetHistoryExecutedCmdCommand"

#include <fstream>
#include <sstream>
#include <string>

DapGetHistoryExecutedCmdCommand::DapGetHistoryExecutedCmdCommand(const std::string& asServicename)
    : DapAbstractCommand(asServicename)
{
}

DapJsonValue DapGetHistoryExecutedCmdCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonArray historyExecutedCmd;
    std::string filePath = params.value(Dap::KeysParam::PATH).toString();

    if(filePath.empty())
    {
        dapWarning() << "[DapGetHistoryExecutedCmdCommand] path not found";
        DapJsonObject resultObj;
        resultObj.insert(RESULT_KEY, DapJsonValue(historyExecutedCmd));
        return DapJsonValue(resultObj);
    }

    std::ifstream file(filePath);
    if(!file.is_open())
    {
        dapWarning() << "[DapGetHistoryExecutedCmdCommand] file is not open";
        DapJsonObject resultObj;
        resultObj.insert(RESULT_KEY, DapJsonValue(historyExecutedCmd));
        return DapJsonValue(resultObj);
    }

    std::string line;
    while(std::getline(file, line))
    {
        // Trim trailing whitespace
        size_t end = line.find_last_not_of(" \t\r\n");
        if(end != std::string::npos)
        {
            line = line.substr(0, end + 1);
        }
        historyExecutedCmd.append(DapJsonValue(line));
    }
    file.close();

    DapJsonObject resultObj;
    resultObj.insert(RESULT_KEY, DapJsonValue(historyExecutedCmd));
    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(DapGetHistoryExecutedCmdCommand, "history")
