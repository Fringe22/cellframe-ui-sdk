#include "DapNodeListRequest.h"
#include "Helpers/CommandKeys.h"

DapNodeListRequest::DapNodeListRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapNodeListRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string nodeUrl = getNodeUrl(a_params);

    if (network.empty()) return getError("The network name is not specified");
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string command = "node list -net " + network;

    return requestToNodeJSON(command, nodeUrl);
}

std::string DapNodeListRequest::requestToNodeText(const Dap::ParamMap& a_params)
{
    auto jsonResult = requestToNode(a_params);
    const std::string& raw = jsonResult.rawString();
    if(raw.empty())
        return {};

    // Extract "result" string value from raw JSON-RPC response
    // Format: { "type": 0, "result": "...", "id": N, "version": N }
    static const char needle[] = "\"result\"";
    size_t keyPos = raw.find(needle);
    if(keyPos == std::string::npos)
        return {};

    size_t colonPos = raw.find(':', keyPos + sizeof(needle) - 1);
    if(colonPos == std::string::npos)
        return {};

    size_t quotePos = raw.find('"', colonPos + 1);
    if(quotePos == std::string::npos)
        return {};

    std::string out;
    for(size_t i = quotePos + 1; i < raw.size(); ++i)
    {
        if(raw[i] == '\\' && i + 1 < raw.size())
        {
            char next = raw[i + 1];
            switch(next)
            {
                case 'n':  out += '\n'; break;
                case 't':  out += '\t'; break;
                case 'r':  out += '\r'; break;
                case '"':  out += '"';  break;
                case '\\': out += '\\'; break;
                case '/':  out += '/';  break;
                default:   out += next; break;
            }
            ++i;
        }
        else if(raw[i] == '"')
        {
            break;
        }
        else
        {
            out += raw[i];
        }
    }
    return out;
}
