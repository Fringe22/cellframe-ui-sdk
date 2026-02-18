/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "OperationContext.h"
#include "CommandKeys.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <DapJsonCpp/DapJsonValue.h>

static DapJsonObject paramMapToJson(const Dap::ParamMap& map)
{
    DapJsonObject obj;
    for(const auto& [k, v] : map)
    {
        obj.insert(k, v);
    }
    return obj;
}

static Dap::ParamMap readParamMap(const DapJsonObject& parent, const std::string& key)
{
    Dap::ParamMap result;
    DapJsonValue val = parent.value(key);
    if(!val.isObject())
        return result;
    DapJsonObject obj = val.toObject();
    for(const auto& k : obj.keys())
    {
        result[k] = obj.value(k).toString();
    }
    return result;
}

std::string OperationContext::toJsonString() const
{
    DapJsonObject json;

    json.insert("commandName", commandName);
    json.insert("bootstrapParams", DapJsonValue(paramMapToJson(bootstrapParams)));
    json.insert("effectiveParams", DapJsonValue(paramMapToJson(effectiveParams)));

    json.insert("queueHash", queueHash);
    json.insert("createdAt", static_cast<int64_t>(createdAt));

    json.insert("sessionId", sessionId);

    json.insert("txHash", txHash);
    json.insert("isExecuting", isExecuting);

    json.insert("needsSign", needsSign);
    json.insert("walletPath", walletPath);
    json.insert("walletAddress", walletAddress);
    json.insert("nativeTicker", nativeTicker);

    json.insert("feeNet", feeNet);
    json.insert("feeNetAddr", feeNetAddr);

    json.insert("nodeUrl", nodeUrl);
    json.insert("nodeMode", nodeMode);
    json.insert("dataPath", dataPath);

    json.insert("requestId", requestId);
    json.insert("startTime", static_cast<int64_t>(startTime));

    return DapJsonDocument(json).toJson();
}

OperationContext OperationContext::fromJsonString(const std::string& jsonStr)
{
    OperationContext ctx;
    if(jsonStr.empty())
        return ctx;

    DapJsonDocument doc = DapJsonDocument::fromJson(jsonStr);
    if(doc.hasError() || !doc.isObject())
        return ctx;

    DapJsonObject json = doc.object();

    ctx.commandName = json.value("commandName").toString();

    // New format: bootstrapParams and effectiveParams
    if(json.contains("bootstrapParams"))
    {
        ctx.bootstrapParams = readParamMap(json, "bootstrapParams");
        ctx.effectiveParams = readParamMap(json, "effectiveParams");
    }
    // Backward compatibility: operationBootstrapParams (intermediate format)
    else if(json.contains("operationBootstrapParams"))
    {
        ctx.bootstrapParams = readParamMap(json, "operationBootstrapParams");
        ctx.effectiveParams = readParamMap(json, "effectiveParams");
    }
    // Backward compatibility: old format with userParams/enrichedParams
    else if(json.contains("userParams"))
    {
        ctx.bootstrapParams = readParamMap(json, "userParams");
        ctx.effectiveParams = readParamMap(json, "enrichedParams");
    }

    // Backward compatibility: if effectiveParams is empty but old fields exist, migrate
    if(ctx.effectiveParams.empty() && !ctx.bootstrapParams.empty())
    {
        ctx.effectiveParams = ctx.bootstrapParams;
        std::string wa = json.value("walletAddress").toString();
        if(!wa.empty())
            ctx.effectiveParams[Dap::KeysParam::WALLET_ADDRESS] = wa;
        std::string fee = json.value("fee").toString();
        if(!fee.empty())
            ctx.effectiveParams[Dap::KeysParam::FEE] = fee;
    }

    ctx.queueHash = json.value("queueHash").toString();
    ctx.createdAt = json.value("createdAt").toInt64();

    ctx.sessionId = json.value("sessionId").toString();

    ctx.txHash = json.value("txHash").toString();
    ctx.isExecuting = json.value("isExecuting").toBool();

    if(json.contains("needsSign"))
        ctx.needsSign = json.value("needsSign").toBool();
    else
        ctx.needsSign = true;

    ctx.walletPath = json.value("walletPath").toString();
    ctx.walletAddress = json.value("walletAddress").toString();
    ctx.nativeTicker = json.value("nativeTicker").toString();

    ctx.feeNet = json.value("feeNet").toString();
    ctx.feeNetAddr = json.value("feeNetAddr").toString();

    ctx.nodeUrl = json.value("nodeUrl").toString();
    ctx.nodeMode = json.value("nodeMode").toString();
    ctx.dataPath = json.value("dataPath").toString();

    ctx.requestId = json.value("requestId").toString();
    ctx.startTime = json.value("startTime").toInt64();

    return ctx;
}
