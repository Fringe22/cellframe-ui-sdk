#pragma once
#include <string>
#include <map>
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif
#include "dap_json.h"
#ifdef __cplusplus
}
#endif

#include <DapJsonCpp/DapJsonDocument.h>

namespace Dap
{

// Replacement for QVariantMap in request parameter passing
using ParamMap = std::map<std::string, std::string>;

/**
 * @brief RAII wrapper for dap_json_t*
 *
 * Owns the JSON node and frees it on destruction.
 * Move-only (no copy) to enforce single ownership.
 *
 * IMPORTANT: dap_json_parse_string() uses zero-copy mode where the parsed
 * tree references the original input buffer via offsets. The raw input string
 * MUST outlive the dap_json_t* pointer. Use the constructor that accepts
 * std::string to ensure the input buffer stays alive.
 */
class DapJsonResult
{
public:
    DapJsonResult() : m_json(nullptr) {}
    explicit DapJsonResult(dap_json_t* json) : m_json(json) {}

    // Constructor that keeps raw input string alive for zero-copy parser
    DapJsonResult(dap_json_t* json, std::string rawInput)
        : m_json(json), m_rawInput(std::move(rawInput)) {}

    ~DapJsonResult()
    {
        if(m_json)
            dap_json_object_free(m_json);
    }

    // Move semantics
    DapJsonResult(DapJsonResult&& other) noexcept
        : m_json(other.m_json)
        , m_rawInput(std::move(other.m_rawInput))
    {
        other.m_json = nullptr;
    }

    DapJsonResult& operator=(DapJsonResult&& other) noexcept
    {
        if(this != &other)
        {
            if(m_json)
                dap_json_object_free(m_json);
            m_json = other.m_json;
            m_rawInput = std::move(other.m_rawInput);
            other.m_json = nullptr;
        }
        return *this;
    }

    // No copy
    DapJsonResult(const DapJsonResult&) = delete;
    DapJsonResult& operator=(const DapJsonResult&) = delete;

    // Access the raw pointer (non-owning)
    dap_json_t* get() const { return m_json; }

    // Release ownership and return raw pointer
    dap_json_t* release()
    {
        dap_json_t* tmp = m_json;
        m_json = nullptr;
        return tmp;
    }

    // Access raw input string (for alternative parsing if needed)
    const std::string& rawString() const { return m_rawInput; }

    bool isNull() const { return !m_json; }
    explicit operator bool() const { return m_json != nullptr; }

private:
    dap_json_t* m_json;
    std::string m_rawInput;  // Keeps input buffer alive for immutable zero-copy mode
};

/**
 * @brief Parsed JSON-RPC response from node
 *
 * Contains "result" and "error" fields extracted from the node response.
 * Both are non-owning pointers into the parent document held by the caller.
 */
struct JsonCommandsRespond
{
    dap_json_t* result = nullptr;   ///< "result" field (non-owning, borrowed from parent)
    std::string error;              ///< Error message (empty if no error)
};

/**
 * @brief Parsed JSON-RPC response using DapJsonCpp (safe deep-copy types)
 *
 * Replacement for JsonCommandsRespond that owns all data via DapJsonValue.
 * No raw pointers, no lifetime issues.
 */
struct JsonDocRespond
{
    DapJsonValue result;            ///< "result" field (deep copy, self-owned)
    std::string error;              ///< Error message (empty if no error)
};

/**
 * @brief Convert DapJsonObject to ParamMap (pure C++)
 *
 * All values converted to std::string via DapJsonValue::toString().
 */
inline ParamMap jsonObjectToParamMap(const DapJsonObject& obj)
{
    ParamMap result;
    for(const auto& key : obj.keys())
    {
        result[key] = obj.value(key).toString();
    }
    return result;
}

/**
 * @brief Convert ParamMap to DapJsonObject (pure C++)
 */
inline DapJsonObject paramMapToJsonObject(const ParamMap& map)
{
    DapJsonObject result;
    for(const auto& [key, value] : map)
    {
        result.insert(key, DapJsonValue(value));
    }
    return result;
}

} // namespace Dap
