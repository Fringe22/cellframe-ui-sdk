#include "DapGetXchangeTxList.h"
#include "Helpers/DapRequestTypes.h"
#include "RequestValidator/Xchange/DapXchangeTxListRequest.h"
#include "Requests/DapRequestBase.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetXchangeTxList"

DapGetXchangeTxList::DapGetXchangeTxList(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetXchangeTxList::executeCommand(const DapJsonObject& params)
{
    std::string currentNodeUrl = nodeUrl();
    std::string walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();

    DapJsonObject walletAddressesObj = params.value(Dap::KeysParam::WALLET_ADDRESSES).toObject();
    std::vector<std::string> netList;
    for(const auto& key : walletAddressesObj.keys())
    {
        netList.push_back(key);
    }

    DapJsonArray resultArray;

    for(const auto& net : netList)
    {
        std::string walletAddr = walletAddressesObj.value(net).toString();

        Dap::ParamMap request = {
            {Dap::KeysParam::WALLET_ADDRESS, walletAddr},
            {Dap::KeysParam::NETWORK_NAME, net},
            {Dap::KeysParam::NODE_URL, currentNodeUrl}
        };

        auto resultJson = DapXchangeTxListRequest(operationContext()).requestToNode(request);
        auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapGetXchangeTxList get list");

        DapJsonValue resultValue = resultStruct.result;
        if(resultValue.isNull() || !resultValue.isArray())
        {
            dapWarning() << "[" LOG_TAG "] The result block is empty, possibly an error.";
            continue;
        }

        DapJsonArray level1 = resultValue.toArray();
        if(level1.isEmpty())
        {
            dapWarning() << "[" LOG_TAG "] The data attachment level has probably been changed.";
            continue;
        }

        DapJsonObject resultObj = level1.at(0).toObject();
        if(resultObj.isEmpty())
        {
            dapWarning() << "[" LOG_TAG "] An empty object was received";
            continue;
        }

        if(!resultObj.contains("transactions"))
        {
            dapWarning() << "[" LOG_TAG "] transactions not found";
            continue;
        }

        DapJsonArray transactions = resultObj.value("transactions").toArray();
        for(int i = 0; i < transactions.size(); ++i)
        {
            DapJsonObject item = transactions.at(i).toObject();
            if(!item.contains("hash"))
            {
                continue;
            }
            DapJsonObject hashObject;
            hashObject.insert("hash", item.value("hash"));
            resultArray.append(DapJsonValue(hashObject));
        }
    }

    DapJsonObject resultObject;
    resultObject.insert("walletName", DapJsonValue(walletName));
    resultObject.insert("orderList", DapJsonValue(resultArray));

    DapJsonObject outputObj;
    outputObj.insert(RESULT_KEY, DapJsonValue(resultObject));
    return DapJsonValue(outputObj);
}

REGISTER_COMMAND_READ(DapGetXchangeTxList, "exchange")
