#include "DapHelpDictionaryCommand.h"
#include "Factory/CommandRegistration.h"
#include "Requests/RequestValidator/DapHelpDictionaryRequest.h"
#include "Requests/DapRequestBase.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <DapJsonCpp/DapJsonValue.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapHelpDictionaryCommand"

static std::string trimRight(const std::string& s)
{
    size_t end = s.find_last_not_of(" \t\r\n");
    return (end == std::string::npos) ? std::string() : s.substr(0, end + 1);
}

static std::vector<std::string> splitLines(const std::string& s)
{
    std::vector<std::string> lines;
    size_t pos = 0;
    while(pos < s.size())
    {
        size_t nl = s.find('\n', pos);
        if(nl == std::string::npos)
        {
            lines.push_back(s.substr(pos));
            break;
        }
        lines.push_back(s.substr(pos, nl - pos));
        pos = nl + 1;
    }
    return lines;
}

DapHelpDictionaryCommand::DapHelpDictionaryCommand(const std::string& asServicename)
    : DapAbstractCommand(asServicename)
{
}

std::string DapHelpDictionaryCommand::nodeText(DapHelpDictionaryRequest& request, const std::string& cmd)
{
    auto jsonResult = request.requestToNode({{"command", cmd}});

    const std::string& raw = jsonResult.rawString();
    dapInfo() << "nodeText('" << cmd << "') rawSize:" << (int)raw.size()
              << " first200:" << raw.substr(0, 200);

    auto respond = DapRequestBase::getJsonResultDoc(jsonResult, cmd);

    if(!respond.error.empty())
    {
        dapWarning() << "nodeText('" << cmd << "') error:" << respond.error;
        return {};
    }

    dapInfo() << "nodeText('" << cmd << "') resultType:" << (int)respond.result.type();

    if(respond.result.isString())
    {
        std::string s = respond.result.toString();
        dapInfo() << "nodeText('" << cmd << "') isString, size:" << (int)s.size();
        return s;
    }

    if(respond.result.isArray())
    {
        DapJsonArray arr = respond.result.toArray();
        dapInfo() << "nodeText('" << cmd << "') isArray, size:" << arr.size();

        std::string text;
        for(int i = 0; i < arr.size(); ++i)
        {
            DapJsonValue elem = arr.at(i);
            dapInfo() << "  elem[" << i << "] type:" << (int)elem.type();

            if(elem.isString())
            {
                if(!text.empty()) text += '\n';
                text += elem.toString();
            }
            else if(elem.isObject())
            {
                DapJsonObject obj = elem.toObject();
                auto keys = obj.keys();
                dapInfo() << "  elem[" << i << "] object keys:" << (int)keys.size();
                for(const auto& key : keys)
                {
                    DapJsonValue val = obj.value(key);
                    if(val.isString())
                    {
                        if(!text.empty()) text += '\n';
                        text += val.toString();
                    }
                }
            }
        }
        dapInfo() << "nodeText('" << cmd << "') extracted size:" << (int)text.size();
        return text;
    }

    dapWarning() << "nodeText('" << cmd << "') result is Null or unexpected type";
    return {};
}

DapJsonValue DapHelpDictionaryCommand::executeCommand(const DapJsonObject& params)
{
    (void)params;
    dapInfo() << "executeCommand started, nodeUrl:" << nodeUrl();

    DapHelpDictionaryRequest request(operationContext());

    std::map<std::string, std::string> helpData = fetchHelpData(request);

    dapInfo() << "fetchHelpData returned" << (int)helpData.size() << "commands";

    DapJsonObject helpDataJson;
    for(const auto& [cmd, output] : helpData)
    {
        helpDataJson.insert(cmd, DapJsonValue(output));
    }

    std::string nodeVersion = trimRight(nodeText(request, "version"));

    dapDebug() << "nodeVersion:" << nodeVersion;

    DapJsonObject result;
    result.insert("helpData", DapJsonValue(helpDataJson));
    result.insert("nodeVersion", DapJsonValue(nodeVersion));

    dapInfo() << "executeCommand finished," << (int)helpData.size() << "commands";

    return DapJsonValue(result);
}

std::map<std::string, std::string> DapHelpDictionaryCommand::fetchHelpData(DapHelpDictionaryRequest& request)
{
    std::map<std::string, std::string> result;

    std::string helpOutput = nodeText(request, "help");
    if(helpOutput.empty())
    {
        dapWarning() << "Empty help output from node";
        return result;
    }

    dapDebug() << "help output size:" << (int)helpOutput.size();

    auto lines = splitLines(helpOutput);
    std::vector<std::string> commandNames;

    for(const auto& line : lines)
    {
        if(line.empty())
            continue;

        if(line[0] == ' ' || line[0] == '\t')
            continue;

        size_t colonPos = line.find(':');
        if(colonPos == std::string::npos || colonPos == 0)
            continue;

        bool isWord = true;
        for(size_t i = 0; i < colonPos; ++i)
        {
            char c = line[i];
            if(!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                 (c >= '0' && c <= '9') || c == '_'))
            {
                isWord = false;
                break;
            }
        }
        if(!isWord)
            continue;

        commandNames.push_back(line.substr(0, colonPos));
    }

    dapInfo() << "Found" << (int)commandNames.size() << "command names from help output";

    for(const auto& commandName : commandNames)
    {
        if(isShuttingDown())
            break;

        std::string cmdHelp = nodeText(request, "help " + commandName);
        result.emplace(commandName, std::move(cmdHelp));
    }

    return result;
}

REGISTER_COMMAND_READ(DapHelpDictionaryCommand, "general")
