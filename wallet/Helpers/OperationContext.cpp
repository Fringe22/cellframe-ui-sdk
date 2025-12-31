/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "OperationContext.h"
#include <QJsonArray>

QJsonObject OperationContext::toJson() const
{
    QJsonObject json;
    
    // Command identity and parameters
    json["commandName"] = commandName;
    json["bootstrapParams"] = QJsonObject::fromVariantMap(bootstrapParams);
    json["effectiveParams"] = QJsonObject::fromVariantMap(effectiveParams);
    
    // Queue management
    json["queueHash"] = queueHash;
    json["createdAt"] = createdAt;
    
    // Session tracking
    json["sessionId"] = sessionId;
    
    // Execution result
    json["txHash"] = txHash;
    json["isExecuting"] = isExecuting;
    
    // Service flags
    json["needsSign"] = needsSign;
    json["walletPath"] = walletPath;
    json["walletAddress"] = walletAddress;
    json["nativeTicker"] = nativeTicker;
    
    // Network fee data (runtime, cannot be changed by user)
    json["feeNet"] = feeNet;
    json["feeNetAddr"] = feeNetAddr;
    
    // Routing context
    json["nodeUrl"] = nodeUrl;
    json["nodeMode"] = nodeMode;
    json["dataPath"] = dataPath;
    
    // Request tracking
    json["requestId"] = requestId;
    json["startTime"] = startTime;
    
    return json;
}

OperationContext OperationContext::fromJson(const QJsonObject& json)
{
    OperationContext ctx;
    
    // Command identity and parameters
    ctx.commandName = json["commandName"].toString();
    
    // New format: bootstrapParams and effectiveParams
    if (json.contains("bootstrapParams")) {
        ctx.bootstrapParams = json["bootstrapParams"].toObject().toVariantMap();
        ctx.effectiveParams = json["effectiveParams"].toObject().toVariantMap();
    }
    // Backward compatibility: operationBootstrapParams (intermediate format)
    else if (json.contains("operationBootstrapParams")) {
        ctx.bootstrapParams = json["operationBootstrapParams"].toObject().toVariantMap();
        ctx.effectiveParams = json["effectiveParams"].toObject().toVariantMap();
    }
    // Backward compatibility: old format with userParams/enrichedParams
    else if (json.contains("userParams")) {
        ctx.bootstrapParams = json["userParams"].toObject().toVariantMap();
        ctx.effectiveParams = json["enrichedParams"].toObject().toVariantMap();
    }
    
    // Backward compatibility: if effectiveParams is empty but old fields exist, migrate
    if (ctx.effectiveParams.isEmpty() && !ctx.bootstrapParams.isEmpty()) {
        ctx.effectiveParams = ctx.bootstrapParams;
        // Migrate old separate fields to effectiveParams (only user-controllable params)
        if (json.contains("walletAddress") && !json["walletAddress"].toString().isEmpty())
            ctx.effectiveParams[Dap::KeysParam::WALLET_ADDRESS] = json["walletAddress"].toString();
        if (json.contains("fee") && !json["fee"].toString().isEmpty())
            ctx.effectiveParams[Dap::KeysParam::FEE] = json["fee"].toString();
        // Note: feeNet and feeNetAddr are now in context, not effectiveParams
    }
    
    // Queue management
    ctx.queueHash = json["queueHash"].toString();
    ctx.createdAt = static_cast<qint64>(json["createdAt"].toDouble());
    
    // Session tracking
    ctx.sessionId = json["sessionId"].toString();
    
    // Execution result
    ctx.txHash = json["txHash"].toString();
    ctx.isExecuting = json["isExecuting"].toBool();
    
    // Service flags
    ctx.needsSign = json["needsSign"].toBool(true);
    ctx.walletPath = json["walletPath"].toString();
    ctx.walletAddress = json["walletAddress"].toString();
    ctx.nativeTicker = json["nativeTicker"].toString();
    
    // Network fee data (runtime)
    ctx.feeNet = json["feeNet"].toString();
    ctx.feeNetAddr = json["feeNetAddr"].toString();
    
    // Routing context
    ctx.nodeUrl = json["nodeUrl"].toString();
    ctx.nodeMode = json["nodeMode"].toString();
    ctx.dataPath = json["dataPath"].toString();
    
    // Request tracking
    ctx.requestId = json["requestId"].toString();
    ctx.startTime = static_cast<qint64>(json["startTime"].toDouble());
    
    return ctx;
}

