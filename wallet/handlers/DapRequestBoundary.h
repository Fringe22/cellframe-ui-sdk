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

/**
 * @brief Convert ParamMap to DapJsonObject (Qt-free path)
 */
inline DapJsonObject toJsonObject(const ParamMap& pmap)
{
    DapJsonObject result;
    for(const auto& [key, value] : pmap)
    {
        result.insert(key, DapJsonValue(value));
    }
    return result;
}

// Forward declaration for mutual recursion with toJsonValue
inline DapJsonValue toJsonValue(const QVariant& var);

/**
 * @brief Convert QVariantMap to DapJsonObject
 *
 * Recursively converts nested QVariantMaps/QVariantLists via toJsonValue.
 */
inline DapJsonObject toJsonObject(const QVariantMap& qmap)
{
    DapJsonObject result;
    for(auto it = qmap.constBegin(); it != qmap.constEnd(); ++it)
    {
        result.insert(it.key().toStdString(), toJsonValue(it.value()));
    }
    return result;
}

/**
 * @brief Convert QVariant to DapJsonValue (handles nested types recursively)
 */
inline DapJsonValue toJsonValue(const QVariant& var)
{
    if(var.isNull() || !var.isValid())
        return DapJsonValue();

    switch(var.typeId())
    {
    case QMetaType::Bool:
        return DapJsonValue(var.toBool());
    case QMetaType::Int:
        return DapJsonValue(var.toInt());
    case QMetaType::LongLong:
        return DapJsonValue(static_cast<int64_t>(var.toLongLong()));
    case QMetaType::Double:
        return DapJsonValue(var.toDouble());
    case QMetaType::QVariantMap:
        return DapJsonValue(toJsonObject(var.toMap()));
    case QMetaType::QVariantList:
    {
        DapJsonArray arr;
        for(const auto& item : var.toList())
            arr.append(toJsonValue(item));
        return DapJsonValue(arr);
    }
    case QMetaType::QStringList:
    {
        DapJsonArray arr;
        for(const auto& s : var.toStringList())
            arr.append(DapJsonValue(s.toStdString()));
        return DapJsonValue(arr);
    }
    default:
        return DapJsonValue(var.toString().toStdString());
    }
}

/**
 * @brief Convert DapJsonValue to QVariant (for Qt layer / QML)
 *
 * Object/Array are serialized to QByteArray of JSON for backward
 * compatibility: all existing consumers use .toByteArray() + QJsonDocument::fromJson().
 */
inline QVariant toQVariant(const DapJsonValue& val)
{
    switch(val.type())
    {
    case DapJsonValue::Null:
        return QVariant();
    case DapJsonValue::Bool:
        return QVariant(val.toBool());
    case DapJsonValue::Int:
        return QVariant(static_cast<qlonglong>(val.toInt64()));
    case DapJsonValue::Double:
        return QVariant(val.toDouble());
    case DapJsonValue::String:
        return QVariant(QString::fromStdString(val.toString()));
    case DapJsonValue::Object:
    {
        DapJsonDocument doc(val.toObject());
        return QVariant(QByteArray::fromStdString(doc.toJson()));
    }
    case DapJsonValue::Array:
    {
        DapJsonDocument doc(val.toArray());
        return QVariant(QByteArray::fromStdString(doc.toJson()));
    }
    }
    return QVariant();
}

/**
 * @brief Convert DapJsonObject to QVariantMap
 */
inline QVariantMap toQVariantMap(const DapJsonObject& obj)
{
    QVariantMap result;
    for(const auto& key : obj.keys())
    {
        result[QString::fromStdString(key)] = toQVariant(obj.value(key));
    }
    return result;
}

} // namespace Dap
