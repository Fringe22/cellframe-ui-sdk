#include "DapGetNodeIPResponse.h"
#include <DapLogCpp/DapLog.h>

#include <string>
#include <sstream>

#define LOG_TAG "DapGetNodeIPResponse"

static bool s_is_node_addr(const std::string& s)
{
    if(s.size() < 7 || s.find("::") == std::string::npos)
        return false;
    for(char c : s)
    {
        if(!isxdigit(c) && c != ':')
            return false;
    }
    return true;
}

static bool s_is_ipv4(const std::string& s)
{
    int dots = 0;
    for(char c : s)
    {
        if(c == '.')
            ++dots;
        else if(!isdigit(c))
            return false;
    }
    return dots == 3;
}

std::map<std::string, std::pair<std::string, int>> DapGetNodeIPResponse::getNodeIPs(const Dap::ParamMap& a_params)
{
    std::map<std::string, std::pair<std::string, int>> result;

    std::string text = DapNodeListRequest::requestToNodeText(a_params);
    if(text.empty())
    {
        dapWarning() << "[DapGetNodeIPResponse] Empty response from node list";
        return result;
    }

    std::istringstream stream(text);
    std::string line;
    while(std::getline(stream, line))
    {
        if(line.empty())
            continue;

        std::istringstream ls(line);
        std::string nodeAddr, ip;
        int port = 0;

        if(!(ls >> nodeAddr >> ip >> port))
            continue;
        if(!s_is_node_addr(nodeAddr) || !s_is_ipv4(ip) || port <= 0)
            continue;

        dapDebug() << "[DapGetNodeIPResponse] Parsed: addr='" << nodeAddr << "' ip='" << ip << "' port=" << port;
        result[nodeAddr] = std::make_pair(ip, port);
    }

    dapInfo() << "[DapGetNodeIPResponse] Total parsed:" << result.size() << "nodes";

    if(result.empty())
    {
        dapWarning() << "[DapGetNodeIPResponse] No valid node entries found in response";
    }

    return result;
}
