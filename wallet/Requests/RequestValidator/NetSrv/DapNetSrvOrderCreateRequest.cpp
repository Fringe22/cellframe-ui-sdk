#include "DapNetSrvOrderCreateRequest.h"
#include "CellframeNode.h"
#include "Helpers/CommandKeys.h"

DapNetSrvOrderCreateRequest::DapNetSrvOrderCreateRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapNetSrvOrderCreateRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    if (network.empty()) return getError("The network is not specified.");

    std::string direction = paramGet(a_params, Dap::KeysParam::DIRECTION);
    if (direction.empty()) return getError("The direction is not specified.");

    std::string srv_uid = paramGet(a_params, Dap::KeysParam::SRV_UID);
    if (srv_uid.empty()) return getError("The srv_uid is not specified.");

    std::string value = paramGet(a_params, Dap::KeysParam::AMOUNT);
    if (value.empty()) return getError("The value is not specified.");

    std::string price_unit = paramGet(a_params, Dap::KeysParam::UNIT);
    if (price_unit.empty()) return getError("The price_unit is not specified.");

    std::string price_token = paramGet(a_params, Dap::KeysParam::TOKEN_NAME);
    if (price_token.empty()) return getError("The tokenName is not specified.");

    std::string units = paramGet(a_params, Dap::KeysParam::UNITS);
    if (units.empty()) return getError("The units is not specified.");

    std::string cert = paramGet(a_params, Dap::KeysParam::CERT_NAME);
    if (cert.empty()) return getError("The certName is not specified.");

    std::string command = "net_srv -net " + network + " order create -direction " + direction + " -srv_uid " + srv_uid + " -price " + value + " -price_unit " + price_unit + " -price_token " + price_token + " -units " + units + " -cert " + cert;

    std::string param;
    param = paramGet(a_params, Dap::KeysParam::REGION);
    if (!param.empty()) command += " -region " + param;
    param = paramGet(a_params, Dap::KeysParam::CONTINENT);
    if (!param.empty()) command += " -continent " + param;
    param = paramGet(a_params, Dap::KeysParam::ADDR);
    if (!param.empty()) command += " -node_addr " + param;
    param = paramGet(a_params, Dap::KeysParam::EXPIRES);
    if (!param.empty()) command += " -expires " + param;
    param = paramGet(a_params, Dap::KeysParam::EXT);
    if (!param.empty()) command += " -ext " + param;
    param = paramGet(a_params, Dap::KeysParam::TX_HASH);
    if (!param.empty()) command += " -tx_cond " + param;

    return requestToNodeJSON(command, nodeUrl);
}
