#include "DapTxCreateJsonRequest.h"
#include "CellframeNode.h"
#include "Helpers/CommandKeys.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonValue.h>

DapTxCreateJsonRequest::DapTxCreateJsonRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapTxCreateJsonRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string jsonStr = paramGet(a_params, Dap::KeysParam::JSON);
    std::string nodeUrl = getNodeUrl(a_params);
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string chain = paramGet(a_params, Dap::KeysParam::CHAIN);

    if(jsonStr.empty()) return getError("The json is not specified");
    if(nodeUrl.empty()) return getError("The node url is not specified.");

    DapJsonDocument txDoc = DapJsonDocument::fromJson(jsonStr);
    if(txDoc.hasError() || txDoc.isNull())
        return getError("Invalid JSON in tx_obj");

    DapJsonObject txStruct;
    txStruct.insert(Dap::KeysParam::CHAIN, DapJsonValue(chain));
    txStruct.insert(Dap::KeysParam::NET, DapJsonValue(network));
    txStruct.insert("tx_obj", txDoc.root());

    std::string arguments = DapJsonDocument(txStruct).toJson();
    if(arguments.empty()) return getError("Failed to serialize tx_struct");

    std::map<std::string, std::string> mapReq;
    mapReq["method"] = "tx_create_json";
    mapReq["arguments"] = arguments;

    std::string response = cellframe_node::getCellframeNodeInterface(nodeUrl)->nodeCommand_MAP(mapReq);
    dap_json_t* json = dap_json_parse_string(response.c_str());
    return Dap::DapJsonResult(json, std::move(response));
}
