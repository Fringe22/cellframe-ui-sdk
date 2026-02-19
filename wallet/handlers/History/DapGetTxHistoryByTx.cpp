#include "DapGetTxHistoryByTx.h"
#include "Helpers/CommandKeys.h"
#include "RequestValidator/DapTxHistoryByTxRequest.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>

DapGetTxHistoryByTx::DapGetTxHistoryByTx(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetTxHistoryByTx::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap paramMap = Dap::jsonObjectToParamMap(params);
    auto respondVar = DapTxHistoryByTxRequest(operationContext()).requestToNode(paramMap);
    auto respond = DapRequestBase::getJsonResultDoc(respondVar, "DapGetTxHistoryByTx");

    auto returnError = [&params](const DapJsonObject& object) -> DapJsonValue
    {
        DapJsonObject errorObject;
        errorObject.insert(ERROR_KEY, DapJsonValue(object));
        DapJsonObject resultPart;
        resultPart.insert(Dap::JsonKeys::TX_HASH, params.value(Dap::KeysParam::TX_HASH));
        resultPart.insert(Dap::JsonKeys::NETWORK_NAME, params.value(Dap::KeysParam::NETWORK_NAME));
        errorObject.insert(RESULT_KEY, DapJsonValue(resultPart));
        return DapJsonValue(errorObject);
    };

    DapJsonValue resultValue = respond.result;
    if(!resultValue.isArray())
    {
        DapJsonObject err;
        err.insert("message", "no array");
        return returnError(err);
    }

    DapJsonArray resultArray = resultValue.toArray();
    if(resultArray.isEmpty())
    {
        DapJsonObject err;
        err.insert("message", "Array is empty");
        return returnError(err);
    }

    DapJsonObject firstTransaction = resultArray.at(0).toObject();
    DapJsonObject trInfo;
    trInfo.insert(Dap::KeysParam::HASH, firstTransaction.value("hash"));
    trInfo.insert(Dap::JsonKeys::TX_CREATED, firstTransaction.value("tx_created"));
    trInfo.insert(Dap::JsonKeys::TOKEN_TICKER, firstTransaction.value("token_ticker"));
    trInfo.insert(Dap::JsonKeys::FIRST_TRANSACTION, firstTransaction.value("first_transaction"));
    trInfo.insert(Dap::JsonKeys::RET_CODE_STR, firstTransaction.value("ret_code_str"));
    trInfo.insert(Dap::JsonKeys::RET_CODE, firstTransaction.value("ret_code"));
    trInfo.insert(Dap::JsonKeys::STATUS, firstTransaction.value("status"));
    trInfo.insert(Dap::JsonKeys::ACTION, firstTransaction.value("action"));

    DapJsonArray items = firstTransaction.value("items").toArray();
    std::string coins, signerNodeAddr, signingAddr, publicKeyHash, senderAddr, signType;

    for(int i = 0; i < items.size(); ++i)
    {
        DapJsonObject item = items.at(i).toObject();
        std::string itemType = item.value("item_type").toString();

        if(itemType == "out_cond")
        {
            if(item.contains("coins"))
                coins = item.value("coins").toString();
            if(item.contains("sig_node_addr"))
                signerNodeAddr = item.value("sig_node_addr").toString();
            if(item.contains("sig_addr"))
                signingAddr = item.value("sig_addr").toString();
        }
        else if(itemType == "sign")
        {
            if(item.contains("pkey_hash"))
                publicKeyHash = item.value("pkey_hash").toString();
            if(item.contains("sender_addr"))
                senderAddr = item.value("sender_addr").toString();
            if(item.contains("sig_type"))
                signType = item.value("sig_type").toString();
        }
    }

    if(!coins.empty())
        trInfo.insert(Dap::JsonKeys::COINS, DapJsonValue(coins));
    if(!signerNodeAddr.empty())
        trInfo.insert(Dap::JsonKeys::SIGNER_NODE_ADDR, DapJsonValue(signerNodeAddr));
    if(!signingAddr.empty())
        trInfo.insert(Dap::JsonKeys::SIGNING_ADDR, DapJsonValue(signingAddr));
    if(!publicKeyHash.empty())
        trInfo.insert(Dap::JsonKeys::PUBLIC_KEY_HASH, DapJsonValue(publicKeyHash));
    if(!senderAddr.empty())
        trInfo.insert(Dap::JsonKeys::SENDER_ADDR, DapJsonValue(senderAddr));
    if(!signType.empty())
        trInfo.insert(Dap::JsonKeys::SIGN_TYPE, DapJsonValue(signType));

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, DapJsonValue(trInfo));

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetTxHistoryByTx, "history")
