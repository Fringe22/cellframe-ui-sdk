#include "DapUpdateLogsCommand.h"
#include "Factory/CommandRegistration.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapUpdateLogsCommand"

#include <fstream>
#include <sstream>

DapUpdateLogsCommand::DapUpdateLogsCommand(const std::string& asServicename,
    const std::string& asLogFile)
    : DapAbstractCommand(asServicename)
    , m_csLogFile(asLogFile)
{
    dapInfo() << "Initialization of DapUpdateLogsCommand...";
}

DapJsonValue DapUpdateLogsCommand::executeCommand(const DapJsonObject& params)
{
    bool hasBufferSize = false;
    if(params.contains("bufferSize"))
    {
        m_bufferSize = params.value("bufferSize").toInt(DEFAULT_BUFFER_SIZE);
        hasBufferSize = true;
    }
    else if(params.contains("params") && params.value("params").isArray())
    {
        DapJsonArray paramsArr = params.value("params").toArray();
        if(!paramsArr.isEmpty())
        {
            m_bufferSize = paramsArr.at(0).toInt(DEFAULT_BUFFER_SIZE);
            hasBufferSize = true;
        }
    }
    else if(params.contains("0"))
    {
        m_bufferSize = params.value("0").toInt(DEFAULT_BUFFER_SIZE);
        hasBufferSize = true;
    }

    if(!hasBufferSize)
    {
        dapWarning() << "[DapUpdateLogsCommand] executeCommand called with empty params";
        DapJsonObject resultObj;
        resultObj.insert(RESULT_KEY, DapJsonValue(DapJsonArray()));
        return DapJsonValue(resultObj);
    }

    if(m_csLogFile.empty() && params.contains(Dap::KeysParam::PATH))
    {
        m_csLogFile = params.value(Dap::KeysParam::PATH).toString();
    }
    readLogFile();

    DapJsonArray resultArr;
    for(const auto& item : m_bufLog)
    {
        resultArr.append(DapJsonValue(item));
    }

    DapJsonObject resultObj;
    resultObj.insert(RESULT_KEY, DapJsonValue(resultArr));
    return DapJsonValue(resultObj);
}

void DapUpdateLogsCommand::readLogFile()
{
    std::ifstream dapLogFile(m_csLogFile);
    if(!dapLogFile.is_open())
    {
        dapWarning() << "The node log file does not open";
        return;
    }

    m_bufLog.clear();
    std::string line;
    while(std::getline(dapLogFile, line))
    {
        m_bufLog.push_back(line);
        if(static_cast<int>(m_bufLog.size()) > m_bufferSize)
        {
            m_bufLog.pop_front();
        }
    }
    dapLogFile.close();
}

REGISTER_COMMAND_READ(DapUpdateLogsCommand, "general")
