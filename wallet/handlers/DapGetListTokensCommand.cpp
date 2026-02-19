#include "DapGetListTokensCommand.h"
#include "Requests/Response/DapListNetworksResponse.h"
#include "Requests/Response/DapListTokensResponse.h"
#include "Factory/CommandRegistration.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

DapGetListTokensCommand::DapGetListTokensCommand(const std::string& asServicename)
    : DapAbstractCommand(asServicename)
{
}

DapJsonValue DapGetListTokensCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonArray array;

    Dap::ParamMap request = Dap::jsonObjectToParamMap(params);
    auto networks = DapListNetworksResponse().getListNetworks(request);

    for(const std::string& net : networks)
    {
        DapJsonObject obj;
        obj.insert("network", DapJsonValue(net));
        DapJsonArray arrTokens;

        Dap::ParamMap netRequest = request;
        netRequest[Dap::KeysParam::NETWORK_NAME] = net;

        auto result = DapListTokensResponse(operationContext()).getListTokens(netRequest);

        for(const auto& [key, item] : result)
        {
            (void)key;
            DapJsonObject tokenObject;
            tokenObject.insert("name", DapJsonValue(item.tokenName));
            tokenObject.insert("type", DapJsonValue(item.type));
            tokenObject.insert("flags", DapJsonValue(item.flags));
            tokenObject.insert("current_supply", DapJsonValue(item.supplyCurrent));
            tokenObject.insert("total_supply", DapJsonValue(item.supplyTotal));
            tokenObject.insert("decimals", DapJsonValue(item.decimals));
            tokenObject.insert("auth_signs", DapJsonValue(item.authValid));
            tokenObject.insert("total_emissions", DapJsonValue(item.totalEmission));

            DapJsonObject tsdObj;
            tsdObj.insert("tsd_ticker_from", DapJsonValue(item.tickerTokenFrom));
            tsdObj.insert("tsd_rate", DapJsonValue(item.emissionRate));
            tokenObject.insert("tsd", DapJsonValue(tsdObj));

            DapJsonArray signaturesArray;
            for(const auto& status : item.statusList)
            {
                DapJsonObject signatureObj;
                signatureObj.insert("sign_key", DapJsonValue(status.hash));
                signatureObj.insert("sign_type", DapJsonValue(status.signType));
                signatureObj.insert("sign_size", DapJsonValue(status.bytes));
                signaturesArray.append(DapJsonValue(signatureObj));
            }
            tokenObject.insert("signatures", DapJsonValue(signaturesArray));

            arrTokens.append(DapJsonValue(tokenObject));
        }

        obj.insert("tokens", DapJsonValue(arrTokens));
        array.append(DapJsonValue(obj));
    }

    DapJsonObject resultObj;
    resultObj.insert(RESULT_KEY, DapJsonValue(array));
    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(DapGetListTokensCommand, "general")
