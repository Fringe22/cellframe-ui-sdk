#include "DapGetNodeIPCommand.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Node/DapNodeListRequest.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <regex>
#include <map>

#define LOG_TAG "DapGetNodeIPCommand"

DapGetNodeIPCommand::DapGetNodeIPCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetNodeIPCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject p = params;
    p.insert(Dap::KeysParam::NODE_URL, nodeUrl());

    DapJsonArray nodeArray;
    std::string nodeAddr = params.value(Dap::KeysParam::ADDR).toString();
    if(!nodeAddr.empty())
    {
        nodeArray.append(DapJsonValue(nodeAddr));
    }
    else if(params.contains(Dap::KeysParam::JSON_ARRAY))
    {
        DapJsonValue jsonArrVal = params.value(Dap::KeysParam::JSON_ARRAY);
        if(jsonArrVal.isArray())
        {
            nodeArray = jsonArrVal.toArray();
        }
        else if(jsonArrVal.isString())
        {
            DapJsonDocument arrDoc = DapJsonDocument::fromJson(jsonArrVal.toString());
            if(arrDoc.isArray())
            {
                nodeArray = arrDoc.array();
            }
        }
    }

    std::string error;
    DapJsonObject resultObj;

    if(!nodeArray.isEmpty())
    {
        std::string result = DapNodeListRequest(operationContext()).requestToNodeText(Dap::jsonObjectToParamMap(p));

        std::map<std::string, std::string> dumpInfo;
        std::map<std::string, std::string> dumpPorts;
        std::regex regular(
            R"(([0-9A-Fa-f]{1,4}(::[0-9A-Fa-f]{1,4}){3})(\s+)(\b((?:\d{1,3}\.){3}\d{1,3})\b)(\s+)(\d{2,5})(\s+)(\w{3},\s\d{2}\s\w{3}\s\d{4}\s\d{2}:\d{2}:\d{2}\s[+-]\d{4}))",
            std::regex::multiline);
        auto matchBegin = std::sregex_iterator(result.begin(), result.end(), regular);
        auto matchEnd = std::sregex_iterator();

        for(std::sregex_iterator it = matchBegin; it != matchEnd; ++it)
        {
            std::smatch match = *it;
            dumpInfo[match[1].str()] = match[4].str();
            dumpPorts[match[1].str()] = match[7].str();
        }

        if(dumpInfo.empty())
        {
            error = result;
        }

        if(nodeArray.size() == 1)
        {
            std::string addr = nodeArray.at(0).toString();
            std::regex addrRegex(R"(^([0-9A-Fa-f\:]{22}))");
            if(!std::regex_match(addr, addrRegex) || addr.size() != 22)
            {
                error = "Address node error: " + addr + ".";
            }
            else
            {
                auto it = dumpInfo.find(addr);
                if(it != dumpInfo.end())
                {
                    DapJsonObject object;
                    object.insert(addr, it->second);
                    object.insert("port", dumpPorts[addr]);
                    resultObj.insert(RESULT_KEY, DapJsonValue(object));
                }
                else
                {
                    DapJsonObject object;
                    object.insert(addr, std::string("unknown ip"));
                    resultObj.insert(RESULT_KEY, DapJsonValue(object));
                }
            }
        }
        else
        {
            DapJsonArray arrResult;
            for(int i = 0; i < nodeArray.size(); ++i)
            {
                std::string item = nodeArray.at(i).toString();
                auto it = dumpInfo.find(item);
                if(it != dumpInfo.end())
                {
                    DapJsonObject object;
                    object.insert(item, it->second);
                    object.insert("port", dumpPorts[item]);
                    arrResult.append(DapJsonValue(object));
                }
                else
                {
                    DapJsonObject object;
                    object.insert(item, std::string("unknown ip"));
                    arrResult.append(DapJsonValue(object));
                }
            }
            resultObj.insert(RESULT_KEY, DapJsonValue(arrResult));
        }
    }
    else
    {
        error = "No nodes are specified.";
    }

    if(!error.empty())
    {
        resultObj.insert(ERROR_KEY, error);
    }

    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(DapGetNodeIPCommand, "node")
