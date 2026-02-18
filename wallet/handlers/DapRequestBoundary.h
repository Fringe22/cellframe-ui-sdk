#pragma once

/**
 * @brief Boundary converters between Qt types and C++ request types
 *
 * These helpers allow Qt-based Handlers to interact with the new
 * pure C++ Request layer. They are TEMPORARY and will be removed
 * when Handlers themselves are migrated to C++.
 *
 * This file MUST live in the Handlers module (not Requests) because
 * Requests is now fully Qt-free.
 */

#include <QString>
#include <QVariantMap>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "DapRequestTypes.h"
#include "Helpers/OperationContext.h"

namespace Dap
{

/**
 * @brief Convert QVariantMap to ParamMap
 *
 * All values are converted to std::string via .toString().toStdString().
 * Suitable for passing handler parameters to Request::requestToNode().
 */
inline ParamMap toParamMap(const QVariantMap& qmap)
{
    ParamMap result;
    for(auto it = qmap.constBegin(); it != qmap.constEnd(); ++it)
    {
        result[it.key().toStdString()] = it.value().toString().toStdString();
    }
    return result;
}

/**
 * @brief Convert ParamMap to QVariantMap
 *
 * All values are converted from std::string to QString.
 * Useful for returning C++ results back to Qt layer.
 */
inline QVariantMap toVariantMap(const ParamMap& map)
{
    QVariantMap result;
    for(const auto& [key, value] : map)
    {
        result[QString::fromStdString(key)] = QString::fromStdString(value);
    }
    return result;
}

/**
 * @brief Convert DapJsonResult to QJsonDocument
 *
 * Uses the raw JSON string directly (bypasses dap_json serializer
 * which has known issues with string escaping and memory).
 */
inline QJsonDocument toQJsonDocument(const DapJsonResult& result)
{
    const std::string& raw = result.rawString();
    if(raw.empty())
        return QJsonDocument();
    return QJsonDocument::fromJson(QByteArray::fromRawData(raw.data(), static_cast<qsizetype>(raw.size())));
}

/**
 * @brief Convert dap_json_t* with access to DapJsonResult for raw string
 *
 * Legacy overload: when only dap_json_t* is available (borrowed pointer
 * from JsonCommandsRespond.result), we must fall back to dap_json_to_string.
 * Prefer using the DapJsonResult overload whenever possible.
 */
inline QJsonDocument toQJsonDocument(dap_json_t* json)
{
    if(!json)
        return QJsonDocument();
    char* str = dap_json_to_string(json);
    if(!str)
        return QJsonDocument();
    QJsonDocument doc = QJsonDocument::fromJson(QByteArray(str));
    free(str);
    return doc;
}

/**
 * @brief Convert dap_json_t* to QJsonValue for inserting into QJsonObject
 */
inline QJsonValue toQJsonValue(dap_json_t* json)
{
    QJsonDocument doc = toQJsonDocument(json);
    if(doc.isObject())
        return doc.object();
    if(doc.isArray())
        return doc.array();
    return QJsonValue();
}

/**
 * @brief Convert DapJsonResult to QVariant (for backward compatibility)
 *
 * Returns QVariant containing QJsonDocument, matching old requestToNode() return.
 */
inline QVariant toQVariant(const DapJsonResult& result)
{
    return QVariant(toQJsonDocument(result));
}

/**
 * @brief Build OperationContext from Qt types (for handler->request boundary)
 *
 * Populates an OperationContext using Qt strings from the handler layer.
 */
inline OperationContext buildContext(const QString& nodeUrl,
                                     const QString& nodeMode = {},
                                     const QString& walletAddress = {},
                                     const QString& walletPath = {},
                                     const QString& dataPath = {})
{
    OperationContext ctx;
    ctx.nodeUrl = nodeUrl.toStdString();
    ctx.nodeMode = nodeMode.toStdString();
    ctx.walletAddress = walletAddress.toStdString();
    ctx.walletPath = walletPath.toStdString();
    ctx.dataPath = dataPath.toStdString();
    return ctx;
}

} // namespace Dap
