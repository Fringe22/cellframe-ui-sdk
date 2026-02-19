#include "DapCreateVPNOrder.h"
#include "Requests/RequestValidator/NetSrv/DapNetSrvOrderCreateRequest.h"
#include "Factory/CommandRegistration.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#include <regex>

DapCreateVPNOrder::DapCreateVPNOrder(const std::string& asServicename)
    : DapAbstractCommand(asServicename)
{
}

DapJsonValue DapCreateVPNOrder::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap requestMap = Dap::jsonObjectToParamMap(params);
    requestMap[Dap::KeysParam::NODE_URL] = nodeUrl();

    auto resultJson = DapNetSrvOrderCreateRequest(operationContext()).requestToNode(requestMap);
    std::string result = resultJson.rawString();

    // Replace newlines and escapes for parsing
    result = std::regex_replace(result, std::regex(R"(\\n)"), " ");
    result = std::regex_replace(result, std::regex(R"([\r\n]+)"), " ");

    DapJsonObject mainResult;
    DapJsonObject resultObject;

    if(result.find("Created order") != std::string::npos)
    {
        mainResult.insert("success", DapJsonValue(true));
        mainResult.insert("message", DapJsonValue("VPN order successfully created"));

        std::regex hashRegex(R"(Created order (\S+))");
        std::smatch hashMatch;
        if(std::regex_search(result, hashMatch, hashRegex))
        {
            mainResult.insert("hash", DapJsonValue(hashMatch.str(1)));
        }
    }
    else
    {
        mainResult.insert("success", DapJsonValue(false));
        mainResult.insert("message", DapJsonValue(result));
        resultObject.insert(ERROR_KEY, DapJsonValue(result));
    }
    resultObject.insert(RESULT_KEY, DapJsonValue(mainResult));

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapCreateVPNOrder, "vpn")
