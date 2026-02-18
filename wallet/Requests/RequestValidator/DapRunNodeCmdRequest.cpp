#include "DapRunNodeCmdRequest.h"
#include "CellframeNode.h"
#include "Helpers/CommandKeys.h"

DapRunNodeCmdRequest::DapRunNodeCmdRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapRunNodeCmdRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string command = paramGet(a_params, Dap::KeysParam::COMMAND_KEY);
    if (command.empty()) return getError("The command is not specified.");

    std::string response = cellframe_node::getCellframeNodeInterface(nodeUrl)->nodeCommand(command, true);
    dap_json_t* json = dap_json_parse_string(response.c_str());
    return Dap::DapJsonResult(json, std::move(response));
}
