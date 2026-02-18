#pragma once
#include <string>
#include <map>
#include "DapRequestTypes.h"
#include "CommandKeys.h"
#include "Helpers/OperationContext.h"

/**
 * @brief Base class for all node request validators/executors
 *
 * Requests receive execution context via constructor:
 *   DapListNetworksRequest(opContext).requestToNode(params)
 *
 * This provides access to:
 * - nodeUrl, nodeMode (routing)
 * - walletAddress, walletPath (wallet context)
 * - sessionId, etc.
 *
 * Pure C++ class - no Qt dependency.
 */
class DapRequestBase
{
public:
    DapRequestBase();
    explicit DapRequestBase(const OperationContext& context);
    virtual ~DapRequestBase() = default;

    // Main entry point: execute request with given parameters
    virtual Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) = 0;

    // Parse node JSON-RPC response into result/error structure.
    // a_resultJson must be a valid parsed JSON root object (non-owning).
    static Dap::JsonCommandsRespond getJsonResult(dap_json_t* a_resultJson, const std::string& a_command);

    // Parse node JSON-RPC response using DapJsonCpp (safe deep-copy types).
    // Parses raw JSON string from DapJsonResult and returns owned DapJsonValue result.
    static Dap::JsonDocRespond getJsonResultDoc(const Dap::DapJsonResult& a_jsonResult, const std::string& a_command);

    // Class name for logging (override in derived classes)
    virtual const char* className() const { return "DapRequestBase"; }

protected:
    // Get nodeUrl from context (priority) or params (fallback)
    std::string getNodeUrl(const Dap::ParamMap& params = {}) const;

    // Get nodeMode from context
    std::string getNodeMode() const { return m_context.nodeMode; }

    // Get full operation context
    const OperationContext& context() const { return m_context; }

    // Send command to node via JSON-RPC and parse response
    Dap::DapJsonResult requestToNodeJSON(const std::string& cmd, const std::string& nodeUrl);

    // Send command to node via CLI (returns raw string)
    std::string requestToNodeCLI(const std::string& cmd, const std::string& nodeUrl);

    // Build JSON error response
    Dap::DapJsonResult getError(const std::string& message);

    // Extract parameter value from map, returns empty string if not found
    static std::string paramGet(const Dap::ParamMap& params, const char* key)
    {
        auto it = params.find(key);
        return (it != params.end()) ? it->second : std::string();
    }

    // Operation context (set via constructor, stored by value)
    OperationContext m_context;
};
