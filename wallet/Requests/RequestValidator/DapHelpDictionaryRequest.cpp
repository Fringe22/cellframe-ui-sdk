#include "DapHelpDictionaryRequest.h"

DapHelpDictionaryRequest::DapHelpDictionaryRequest(const OperationContext& context)
    : DapRequestBase(context)
{
}

Dap::DapJsonResult DapHelpDictionaryRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string url = getNodeUrl(a_params);
    if(url.empty())
        return getError("The node url is not specified.");

    std::string command = paramGet(a_params, "command");
    if(command.empty())
        return getError("The command is not specified.");

    return requestToNodeJSON(command, url);
}
