#include "DapSaveHistoryExecutedCmdCommand.h"
#include "Factory/CommandRegistration.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapSaveHistoryExecutedCmdCommand"

#include <fstream>
#include <chrono>
#include <iomanip>
#include <sstream>

DapSaveHistoryExecutedCmdCommand::DapSaveHistoryExecutedCmdCommand(const std::string& asServicename)
    : DapAbstractCommand(asServicename)
{
}

DapJsonValue DapSaveHistoryExecutedCmdCommand::executeCommand(const DapJsonObject& params)
{
    std::string command = params.value(Dap::KeysParam::COMMAND_KEY).toString();
    std::string filePath = params.value(Dap::KeysParam::PATH).toString();

    if(filePath.empty())
    {
        dapWarning() << "[DapSaveHistoryExecutedCmdCommand] path not found";
        return DapJsonValue();
    }

    std::ofstream file(filePath, std::ios::app);
    if(!file.is_open())
    {
        return DapJsonValue();
    }

    auto now = std::chrono::system_clock::now();
    auto timeT = std::chrono::system_clock::to_time_t(now);
    std::tm tmBuf;
#ifdef _WIN32
    localtime_s(&tmBuf, &timeT);
#else
    localtime_r(&timeT, &tmBuf);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tmBuf, "%d.%m.%y - %H:%M:%S");
    std::string formattedDateTime = oss.str();

    file << '[' << formattedDateTime << "] " << command << '\n';
    file.close();

    return DapJsonValue();
}

REGISTER_COMMAND_READ(DapSaveHistoryExecutedCmdCommand, "history")
