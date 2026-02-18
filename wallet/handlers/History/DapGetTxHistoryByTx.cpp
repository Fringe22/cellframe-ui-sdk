#include "DapGetTxHistoryByTx.h"
#include "DapRequestBoundary.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/DapTxHistoryByTxRequest.h"

DapGetTxHistoryByTx::DapGetTxHistoryByTx(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetTxHistoryByTx::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto respondVar = DapTxHistoryByTxRequest(operationContext()).requestToNode(Dap::toParamMap(args.toMap()));
    auto respond = DapRequestBase::getJsonResult(respondVar.get(), "DapGetTxHistoryByTx");
    QJsonDocument respondDoc = Dap::toQJsonDocument(respond.result);

    auto returnError = [this, &args](const QJsonObject& object) -> QVariant
    {
        QVariantMap paramsMap = args.toMap();
        QJsonObject errorObject;
        errorObject.insert(ERROR_KEY, object);
        errorObject.insert(RESULT_KEY, QJsonObject{{Dap::JsonKeys::TX_HASH, paramsMap.value(Dap::KeysParam::TX_HASH).toString()}
                                                   ,{Dap::JsonKeys::NETWORK_NAME, paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString()}});

        QJsonDocument resultDoc;
        resultDoc.setObject(errorObject);
        return resultDoc.toJson();
    };

    QJsonObject resultObject;
    QJsonObject trInfo;
    if(!respondDoc.isArray()) return returnError({{"message", "no array"}});
    if(respondDoc.array().isEmpty()) return returnError({{"message", "Array is empty"}});

    QJsonArray resultArray = respondDoc.array();
    QJsonObject firstTransaction = resultArray[0].toObject();
    
    trInfo.insert(Dap::KeysParam::HASH, firstTransaction.value("hash"));
    trInfo.insert(Dap::JsonKeys::TX_CREATED, firstTransaction.value("tx_created"));
    trInfo.insert(Dap::JsonKeys::TOKEN_TICKER, firstTransaction.value("token_ticker"));
    trInfo.insert(Dap::JsonKeys::FIRST_TRANSACTION, firstTransaction.value("first_transaction"));
    trInfo.insert(Dap::JsonKeys::RET_CODE_STR, firstTransaction.value("ret_code_str"));
    trInfo.insert(Dap::JsonKeys::RET_CODE, firstTransaction.value("ret_code"));
    trInfo.insert(Dap::JsonKeys::STATUS, firstTransaction.value("status"));
    trInfo.insert(Dap::JsonKeys::ACTION, firstTransaction.value("action"));
    
    QJsonArray items = firstTransaction.value("items").toArray();
    
    QString coins;
    QString signerNodeAddr;
    QString signingAddr;
    QString publicKeyHash;
    QString senderAddr;
    QString signType;
    
    for (const QJsonValue& itemValue : items)
    {
        QJsonObject item = itemValue.toObject();
        QString itemType = item.value("item_type").toString();
        
        if (itemType == "out_cond")
        {
            if (item.contains("coins"))
                coins = item.value("coins").toString();
            if (item.contains("sig_node_addr"))
                signerNodeAddr = item.value("sig_node_addr").toString();
            if (item.contains("sig_addr"))
                signingAddr = item.value("sig_addr").toString();
        }
        else if (itemType == "sign")
        {
            if (item.contains("pkey_hash"))
                publicKeyHash = item.value("pkey_hash").toString();
            if (item.contains("sender_addr"))
                senderAddr = item.value("sender_addr").toString();
            if (item.contains("sig_type"))
                signType = item.value("sig_type").toString();
        }
    }
    
    if (!coins.isEmpty())
        trInfo.insert(Dap::JsonKeys::COINS, coins);
    if (!signerNodeAddr.isEmpty())
        trInfo.insert(Dap::JsonKeys::SIGNER_NODE_ADDR, signerNodeAddr);
    if (!signingAddr.isEmpty())
        trInfo.insert(Dap::JsonKeys::SIGNING_ADDR, signingAddr);
    if (!publicKeyHash.isEmpty())
        trInfo.insert(Dap::JsonKeys::PUBLIC_KEY_HASH, publicKeyHash);
    if (!senderAddr.isEmpty())
        trInfo.insert(Dap::JsonKeys::SENDER_ADDR, senderAddr);
    if (!signType.isEmpty())
        trInfo.insert(Dap::JsonKeys::SIGN_TYPE, signType);
    
    resultObject.insert(RESULT_KEY, trInfo);

    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetTxHistoryByTx, "history")
