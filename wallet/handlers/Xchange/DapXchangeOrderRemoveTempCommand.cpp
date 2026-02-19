#include "DapXchangeOrderRemoveTempCommand.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include "Helpers/CommandKeys.h"
#include "Requests/RequestValidator/Xchange/DapXchangeOrederRemoveRequest.h"
#include "Requests/DapRequestBase.h"
#include <DapJsonCpp/DapJsonDocument.h>

DapXchangeOrderRemoveTempCommand::DapXchangeOrderRemoveTempCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapXchangeOrderRemoveTempCommand::executeCommand(const DapJsonObject& params)
{
    std::string network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string wallet = params.value(Dap::KeysParam::WALLET_NAME).toString();
    std::string hash = params.value(Dap::KeysParam::TX_HASH).toString();
    std::string fee = params.value(Dap::KeysParam::FEE).toString();

    Dap::ParamMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::WALLET_NAME, wallet},
        {Dap::KeysParam::TX_HASH, hash},
        {Dap::KeysParam::FEE, fee},
        {Dap::KeysParam::NODE_URL, nodeUrl()}
    };

    auto resultJson = DapXchangeOrederRemoveRequest(operationContext()).requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapXchangeOrderRemoveTempCommand");

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);

    std::string queueHash = operationContext().queueHash;
    if(queueHash.empty())
    {
        queueHash = params.value(Dap::KeysParam::HASH_QUEUE_KEY).toString();
    }
    std::string walletAddress = operationContext().walletAddress;
    if(walletAddress.empty())
    {
        walletAddress = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    }
    if(!queueHash.empty())
    {
        resultObject.insert(Dap::KeysParam::HASH_QUEUE_KEY, DapJsonValue(queueHash));
    }
    if(!walletAddress.empty())
    {
        resultObject.insert(Dap::KeysParam::WALLET_ADDRESS, DapJsonValue(walletAddress));
    }

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapXchangeOrderRemoveTempCommand, "exchange")
