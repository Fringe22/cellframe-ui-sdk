#include "DapWalletAcitiveDeactiveRequest.h"
#include "Helpers/CommandKeys.h"

DapWalletAcitiveDeactiveRequest::DapWalletAcitiveDeactiveRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapWalletAcitiveDeactiveRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);
    std::string target = paramGet(a_params, Dap::CommandParamKeys::COMMAND_KEY);
    std::string name = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string pass = paramGet(a_params, Dap::JsonKeys::PASSWORD);
    std::string ttl = paramGet(a_params, Dap::JsonKeys::TTL);

    if (nodeUrl.empty()) return getError("The nodeUrl name is not specified");
    if (target.empty()) return getError("The target name is not specified");
    if (name.empty()) return getError("The wallet name is not specified");

    bool activate = target == "activate";
    std::string password = activate ? (" -password " + pass) : "";

    std::string command = "wallet " + target + " -w " + name + password;

    if (activate) command += " -ttl " + ttl;

    return requestToNodeJSON(command, nodeUrl);
}
