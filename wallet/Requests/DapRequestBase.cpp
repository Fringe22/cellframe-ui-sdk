#include "DapRequestBase.h"
#include "CellframeNode.h"
#include <DapLogCpp/DapLog.h>
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonValue.h>

#define LOG_TAG "DapRequestBase"

DapRequestBase::DapRequestBase()
{
}

DapRequestBase::DapRequestBase(const OperationContext& context)
    : m_context(context)
{
}

std::string DapRequestBase::getNodeUrl(const Dap::ParamMap& params) const
{
    // Context nodeUrl takes priority, fallback to params for backward compatibility
    if(!m_context.nodeUrl.empty())
    {
        return m_context.nodeUrl;
    }
    auto it = params.find("nodeUrl");
    if(it != params.end())
    {
        return it->second;
    }
    return {};
}

Dap::DapJsonResult DapRequestBase::requestToNodeJSON(const std::string& cmd, const std::string& nodeUrl)
{
    std::string response = cellframe_node::getCellframeNodeInterface(nodeUrl)->nodeCommand(cmd, true);
    if(response.empty())
    {
        return Dap::DapJsonResult(nullptr);
    }
    dap_json_t* json = dap_json_parse_string(response.c_str());
    // Keep raw string alive: dap_json uses zero-copy immutable mode
    // where input_buffer points directly into the original string
    return Dap::DapJsonResult(json, std::move(response));
}

std::string DapRequestBase::requestToNodeCLI(const std::string& cmd, const std::string& nodeUrl)
{
    return cellframe_node::getCellframeNodeInterface(nodeUrl)->nodeCommand(cmd, false);
}

Dap::DapJsonResult DapRequestBase::getError(const std::string& message)
{
    dapDebug() << "[" << className() << "] " << message;
    DapJsonObject errObj;
    errObj.insert("errors", DapJsonValue(message));
    std::string jsonStr = DapJsonDocument(errObj).toJson();
    dap_json_t* json = dap_json_parse_string(jsonStr.c_str());
    return Dap::DapJsonResult(json, std::move(jsonStr));
}

Dap::JsonCommandsRespond DapRequestBase::getJsonResult(dap_json_t* a_resultJson, const std::string& a_command)
{
    Dap::JsonCommandsRespond respond;

    if(!a_resultJson)
    {
        dapWarning() << "Couldn't get JsonDocument (" << a_command << ")";
        return respond;
    }

    // Check for top-level "errors" string
    const char* topError = dap_json_object_get_string(a_resultJson, "errors");
    if(topError)
    {
        respond.error = topError;
        respond.result = dap_json_object_get_object(a_resultJson, "result");
        if(!respond.result)
        {
            dap_json_t* arr = dap_json_object_get_array(a_resultJson, "result");
            respond.result = arr;
        }
        return respond;
    }

    // Check for nested errors in result[0].errors[0]
    dap_json_t* resultVal = dap_json_object_get_array(a_resultJson, "result");
    if(!resultVal)
    {
        resultVal = dap_json_object_get_object(a_resultJson, "result");
    }

    if(resultVal && dap_json_is_array(resultVal) && dap_json_array_length(resultVal) > 0)
    {
        dap_json_t* firstElem = dap_json_array_get_idx(resultVal, 0);
        if(firstElem && dap_json_is_object(firstElem))
        {
            dap_json_t* errorsArr = dap_json_object_get_array(firstElem, "errors");
            if(errorsArr && dap_json_array_length(errorsArr) > 0)
            {
                dap_json_t* errorObj = dap_json_array_get_idx(errorsArr, 0);
                if(errorObj && dap_json_is_object(errorObj))
                {
                    std::string resultError;

                    const char* code = dap_json_object_get_string(errorObj, "code");
                    if(code)
                    {
                        resultError += " Code: ";
                        resultError += code;
                    }
                    else
                    {
                        dapWarning() << "[DapRequestBase] [getJsonResult] Changed the error output for command --" << a_command << "-- The -code- element was not found";
                    }

                    int msgVal = dap_json_object_get_int(errorObj, "message");
                    if(dap_json_object_has_key(errorObj, "message"))
                    {
                        resultError += " Message: ";
                        resultError += std::to_string(msgVal);
                    }
                    else
                    {
                        dapWarning() << "[DapRequestBase] [getJsonResult] Changed the error output for command --" << a_command << "-- The -message- element was not found";
                    }

                    if(resultError.empty())
                    {
                        respond.error = "There have been changes in the responses from the node.";
                        dapWarning() << "[DapRequestBase] [getJsonResult] Changed the error output for command --" << a_command << "-- The null element does not contain the error element.";
                    }
                    else
                    {
                        respond.error = resultError;
                    }
                }
                else
                {
                    respond.error = "There have been changes in the responses from the node.";
                    dapWarning() << "[DapRequestBase] [getJsonResult] Changed the error output for command --" << a_command << "-- The array is empty.";
                }
            }
        }
    }

    respond.result = resultVal;
    return respond;
}

Dap::JsonDocRespond DapRequestBase::getJsonResultDoc(const Dap::DapJsonResult& a_jsonResult, const std::string& a_command)
{
    Dap::JsonDocRespond respond;

    if(a_jsonResult.rawString().empty())
    {
        dapWarning() << "Couldn't get JsonDocument (" << a_command << ")";
        return respond;
    }

    DapJsonDocument doc = DapJsonDocument::fromJson(a_jsonResult.rawString());
    if(doc.hasError() || doc.isNull())
    {
        dapWarning() << "Couldn't parse JsonDocument (" << a_command << "): " << doc.errorString();
        return respond;
    }

    DapJsonObject root = doc.object();

    // Check for top-level "errors" string
    DapJsonValue topError = root.value("errors");
    if(topError.isString())
    {
        respond.error = topError.toString();
        respond.result = root.value("result");
        return respond;
    }

    // Extract result (can be array or object)
    DapJsonValue resultVal = root.value("result");

    // Check for nested errors in result[0].errors[0]
    if(resultVal.isArray())
    {
        DapJsonArray arr = resultVal.toArray();
        if(arr.size() > 0)
        {
            DapJsonValue firstElem = arr.at(0);
            if(firstElem.isObject())
            {
                DapJsonObject firstObj = firstElem.toObject();
                DapJsonValue errorsVal = firstObj.value("errors");
                if(errorsVal.isArray())
                {
                    DapJsonArray errorsArr = errorsVal.toArray();
                    if(errorsArr.size() > 0)
                    {
                        DapJsonValue errorVal = errorsArr.at(0);
                        if(errorVal.isObject())
                        {
                            DapJsonObject errObj = errorVal.toObject();
                            std::string resultError;

                            DapJsonValue code = errObj.value("code");
                            if(!code.isNull())
                            {
                                resultError += " Code: ";
                                resultError += code.toString();
                            }
                            else
                            {
                                dapWarning() << "[DapRequestBase] [getJsonResultDoc] Changed the error output for command --" << a_command << "-- The -code- element was not found";
                            }

                            DapJsonValue msg = errObj.value("message");
                            if(!msg.isNull())
                            {
                                resultError += " Message: ";
                                resultError += msg.toString();
                            }
                            else
                            {
                                dapWarning() << "[DapRequestBase] [getJsonResultDoc] Changed the error output for command --" << a_command << "-- The -message- element was not found";
                            }

                            if(resultError.empty())
                            {
                                respond.error = "There have been changes in the responses from the node.";
                                dapWarning() << "[DapRequestBase] [getJsonResultDoc] Changed the error output for command --" << a_command << "-- The null element does not contain the error element.";
                            }
                            else
                            {
                                respond.error = resultError;
                            }
                        }
                        else
                        {
                            respond.error = "There have been changes in the responses from the node.";
                            dapWarning() << "[DapRequestBase] [getJsonResultDoc] Changed the error output for command --" << a_command << "-- The array is empty.";
                        }
                    }
                }
            }
        }
    }

    respond.result = resultVal;
    return respond;
}

