#include "DapAbstractTransactionCommand.h"
#include "dap_chain_tx_compose.h"
#include "CellframeNode.h"
#include "Helpers/CommandKeys.h"
#include "dap_chain_datum_tx_items.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <fstream>
#include <functional>
#include <cstring>
#include <vector>
#include <algorithm>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#endif

#define LOG_TAG "DapAbstractTransactionCommand"

namespace
{
void saveJsonToFile(const std::string& jsonStr, const std::string& filePath)
{
    std::ofstream file(filePath);
    if(!file.is_open())
    {
        dapWarning() << "[" LOG_TAG "] Error opening file:" << filePath;
        return;
    }
    file << jsonStr;
}

const std::map<std::string, DapAbstractTransactionCommand::NetInfo> makeNetMap()
{
    return {
        {"riemann",  {0x000000000000dddd, "tKEL"}},
        {"raiden",   {0x000000000000bbbb, "tCELL"}},
        {"KelVPN",   {0x1807202300000000, "KEL"}},
        {"Backbone", {0x0404202200000000, "CELL"}},
        {"mileena",  {0x000000000000cccc, "tMIL"}},
        {"subzero",  {0x000000000000acca, "tCELL"}}
    };
}

const std::map<std::string, DapAbstractTransactionCommand::ChainsInfo> makeChainsIdMap()
{
    return {
        {"riemann",  {{.uint64 = 0}, {.uint64 = 1}}},
        {"raiden",   {{.uint64 = 0}, {.uint64 = 1}}},
        {"KelVPN",   {{.uint64 = 0}, {.uint64 = 1}}},
        {"Backbone", {{.uint64 = 0}, {.uint64 = 2}}},
        {"mileena",  {{.uint64 = 0}, {.uint64 = 1}}},
        {"subzero",  {{.uint64 = 0}, {.uint64 = 1}}}
    };
}
} // namespace

const std::map<std::string, DapAbstractTransactionCommand::NetInfo> DapAbstractTransactionCommand::s_netMap = makeNetMap();
const std::map<std::string, DapAbstractTransactionCommand::ChainsInfo> DapAbstractTransactionCommand::s_chainsIdMap = makeChainsIdMap();

DapAbstractTransactionCommand::DapAbstractTransactionCommand(const std::string& name)
    : DapTransactionBaseCommand(name)
{
}

DapAbstractTransactionCommand::~DapAbstractTransactionCommand()
{
}

DapJsonValue DapAbstractTransactionCommand::executeCommand(const DapJsonObject& params)
{
    DapTransactionBaseCommand::executeCommand(params);
    DapJsonObject paramsCopy = params;
    std::string message = checkParams(paramsCopy);

    auto getErrorResult = [this, &paramsCopy](const DapJsonObject& errorObject,
                                              const DapJsonObject& result = DapJsonObject()) -> DapJsonValue
    {
        DapJsonObject resultObject;
        resultObject.insert(ERROR_KEY, DapJsonValue(errorObject));
        DapJsonObject infoObject;
        infoObject.insert(Dap::JsonKeys::SUCCESS, DapJsonValue(false));
        infoObject.insert("message", errorObject.value("message"));
        resultObjectUpdate(infoObject, paramsCopy);
        resultObject.insert(RESULT_KEY, DapJsonValue(infoObject));
        dapDebug() << "[" LOG_TAG "] The transaction has not been sent!";
        dapDebug() << "[" LOG_TAG "] message:" << errorObject.value("message").toString();
        if(!result.isEmpty())
        {
            dapWarning() << "[" LOG_TAG "] Result:" << DapJsonDocument(result).toJson();
        }
        return DapJsonValue(resultObject);
    };

    if(!message.empty() && message != "OK")
    {
        DapJsonObject errObj;
        errObj.insert("message", DapJsonValue(message));
        return getErrorResult(errObj);
    }

    std::string createTxResult = createTx(paramsCopy);
    DapJsonDocument txDoc = DapJsonDocument::fromJson(createTxResult);
    DapJsonObject txObject = txDoc.object();

    if(txObject.isEmpty())
    {
        DapJsonObject errObj;
        errObj.insert("message", DapJsonValue(std::string("No response has been received from the node")));
        return getErrorResult(errObj, txObject);
    }
    if(txObject.contains("error"))
    {
        std::string errorMessage = txObject.value("error").toString();
        DapJsonObject errObj;
        errObj.insert("message", DapJsonValue(errorMessage));
        return getErrorResult(errObj, txObject);
    }
    if(!txObject.contains("result"))
    {
        DapJsonObject errObj;
        errObj.insert("message", DapJsonValue(std::string("There is no result block in the response.")));
        return getErrorResult(errObj, txObject);
    }
    DapJsonValue resultBlock = txObject.value("result");
    if(!resultBlock.isArray() || resultBlock.toArray().isEmpty())
    {
        DapJsonObject errObj;
        errObj.insert("message", DapJsonValue(std::string("There have been changes in the output of the node.")));
        return getErrorResult(errObj, txObject);
    }

    DapJsonArray resultArray = resultBlock.toArray();
    DapJsonArray allErrors;
    DapJsonObject detailsObj;

    std::function<void(const DapJsonValue&)> collectErrors;
    collectErrors = [&allErrors, &collectErrors](const DapJsonValue& errorsValue)
    {
        if(errorsValue.isString())
        {
            DapJsonObject errObj;
            errObj.insert("message", errorsValue);
            allErrors.append(DapJsonValue(errObj));
        }
        else if(errorsValue.isArray())
        {
            DapJsonArray errArray = errorsValue.toArray();
            for(int i = 0; i < errArray.size(); ++i)
            {
                DapJsonValue errItem = errArray.at(i);
                if(errItem.isObject())
                {
                    DapJsonObject errObj = errItem.toObject();
                    if(errObj.contains("errors"))
                    {
                        collectErrors(errObj.value("errors"));
                    }
                    else if(errObj.contains("message"))
                    {
                        allErrors.append(errItem);
                    }
                }
                else if(errItem.isString())
                {
                    DapJsonObject errObj;
                    errObj.insert("message", errItem);
                    allErrors.append(DapJsonValue(errObj));
                }
            }
        }
    };

    for(int i = 0; i < resultArray.size(); ++i)
    {
        DapJsonValue item = resultArray.at(i);
        if(!item.isObject()) continue;
        DapJsonObject itemObj = item.toObject();

        if(itemObj.contains("errors"))
        {
            collectErrors(itemObj.value("errors"));
        }

        if(itemObj.contains("total_items"))
        {
            detailsObj.insert("total_items", itemObj.value("total_items"));
        }
        if(itemObj.contains("valid_items"))
        {
            detailsObj.insert("valid_items", itemObj.value("valid_items"));
        }
        if(itemObj.contains("tx_create"))
        {
            detailsObj.insert("tx_create", itemObj.value("tx_create"));
        }
    }

    if(!allErrors.isEmpty())
    {
        std::string messageStr;
        int count = 1;
        for(int i = 0; i < allErrors.size(); ++i)
        {
            DapJsonObject errObj = allErrors.at(i).toObject();
            std::string errMsg = errObj.value("message").toString();
            int errCode = errObj.value("code").toInt(-1);

            if(!messageStr.empty())
            {
                messageStr += " ";
            }
            if(errCode >= 0)
            {
                messageStr += std::to_string(count) + ") [" + std::to_string(errCode) + "] " + errMsg + ".";
            }
            else
            {
                messageStr += std::to_string(count) + ") " + errMsg + ".";
            }
            count++;
        }

        detailsObj.insert("errors", DapJsonValue(allErrors));
        DapJsonObject errObj;
        errObj.insert("message", DapJsonValue(messageStr));
        errObj.insert("details", DapJsonValue(detailsObj));
        return getErrorResult(errObj, txObject);
    }

    DapJsonObject resultTxObject = resultArray.at(0).toObject();

    DapJsonObject infoObject;
    if(resultTxObject.contains("hash"))
    {
        infoObject.insert(Dap::JsonKeys::TX_HASH, resultTxObject.value("hash"));
        infoObject.insert(Dap::JsonKeys::SUCCESS, DapJsonValue(true));
    }
    else
    {
        infoObject.insert(Dap::JsonKeys::SUCCESS, DapJsonValue(false));
    }
    resultObjectUpdate(infoObject, paramsCopy);
    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, DapJsonValue(infoObject));

    return DapJsonValue(resultObject);
}

std::string DapAbstractTransactionCommand::createTx(const DapJsonObject& data)
{
    std::string dataPath = operationContext().dataPath;
    std::string nodeUrlStr = operationContext().nodeUrl;
    std::string walletName = data.value(Dap::KeysParam::WALLET_NAME).toString();
    std::string walletPath = operationContext().walletPath;
    std::string networkName = data.value(Dap::KeysParam::NETWORK_NAME).toString();

    auto getError = [](const std::string& error) -> std::string
    {
        DapJsonObject txStruct;
        txStruct.insert(Dap::JsonKeys::ERROR_KEY, DapJsonValue(error));
        return DapJsonDocument(txStruct).toJson();
    };

    std::string errorMessage;
    std::string jsonTx = preparationJson(data, errorMessage);

    if(jsonTx.empty()) return getError(errorMessage);
    if(!dataPath.empty())
    {
        saveJsonToFile(jsonTx, dataPath + "/" + name() + "_TxJson.json");
    }

    if(data.contains(Dap::KeysParam::TSD_ARRAY))
    {
        DapJsonArray tsdArray;
        DapJsonValue tsdVal = data.value(Dap::KeysParam::TSD_ARRAY);
        if(tsdVal.isArray())
        {
            tsdArray = tsdVal.toArray();
        }
        else if(tsdVal.isString())
        {
            DapJsonDocument doc = DapJsonDocument::fromJson(tsdVal.toString());
            if(doc.hasError() || doc.isNull())
            {
                return getError("TSD section creation failed, doc is null");
            }
            if(!doc.isArray())
            {
                return getError("TSD section creation failed");
            }
            tsdArray = doc.array();
        }
        if(tsdArray.isEmpty())
        {
            return getError("TSD section creation failed");
        }

        auto countDataItems = [](const std::string& json) -> int
        {
            DapJsonDocument objDoc = DapJsonDocument::fromJson(json);
            if(objDoc.hasError() || !objDoc.isObject()) return -1;
            DapJsonObject obj = objDoc.object();
            if(!obj.contains("items")) return -1;
            DapJsonArray items = obj.value("items").toArray();
            int count = 0;
            for(int i = 0; i < items.size(); ++i)
            {
                DapJsonObject itemObj = items.at(i).toObject();
                if(itemObj.value("type").toString() == "data")
                {
                    count++;
                }
            }
            return count;
        };

        int beforeDataCount = countDataItems(jsonTx);
        if(beforeDataCount < 0)
        {
            return getError("JSON structure validation failed: missing 'items' field");
        }

        jsonTx = addTsdSection(jsonTx, tsdArray, errorMessage);

        if(!errorMessage.empty())
        {
            return getError(errorMessage);
        }
        if(jsonTx.empty()) return getError("Let Json after adding tsd.");
        if(!dataPath.empty())
        {
            saveJsonToFile(jsonTx, dataPath + "/" + name() + "_TSD_TxJson.json");
        }

        int afterDataCount = countDataItems(jsonTx);
        if(afterDataCount < 0)
        {
            return getError("JSON structure validation failed: missing 'items' field");
        }

        int diffCount = afterDataCount - beforeDataCount;
        if(diffCount != static_cast<int>(tsdArray.size()))
        {
            return getError("TSD section creation failed: expected to add " +
                            std::to_string(tsdArray.size()) + " data sections, but added " +
                            std::to_string(diffCount) + " (before " + std::to_string(beforeDataCount) +
                            ", after " + std::to_string(afterDataCount) + ")");
        }
    }

    bool isSignWallet = operationContext().needsSign;

    if(isSignWallet)
    {
        errorMessage.clear();
        jsonTx = signTx(jsonTx, walletName, walletPath, networkName, errorMessage);
        if(!errorMessage.empty())
        {
            return getError(errorMessage);
        }
        if(jsonTx.empty())
        {
            return getError("Transaction signing failed: signTx() returned empty result. "
                           "Check wallet permissions and signature configuration.");
        }
        if(!dataPath.empty())
        {
            saveJsonToFile(jsonTx, dataPath + "/" + name() + "_TxJsonSigned.json");
        }
    }
    else
    {
        errorMessage.clear();
        jsonTx = addSignSection(jsonTx, walletName, errorMessage);
        if(!errorMessage.empty())
        {
            return getError(errorMessage);
        }
        if(jsonTx.empty())
        {
            return getError("Adding sign section failed for node wallet.");
        }
        if(!dataPath.empty())
        {
            saveJsonToFile(jsonTx, dataPath + "/" + name() + "_TxJsonWithSign.json");
        }
    }

    DapJsonObject txStruct;
    DapJsonDocument txDoc = DapJsonDocument::fromJson(jsonTx);
    txStruct.insert(Dap::KeysParam::CHAIN, DapJsonValue(std::string("main")));
    txStruct.insert(Dap::KeysParam::NET, DapJsonValue(networkName));
    txStruct.insert("tx_obj", txDoc.root());

    std::string arguments = DapJsonDocument(txStruct).toJson();
    return sendTx(arguments, nodeUrlStr);
}

std::string DapAbstractTransactionCommand::addTsdSection(const std::string& txJson,
                                                         const DapJsonArray& tsdArray,
                                                         std::string& errorMessage)
{
    dap_chain_datum_tx_t* s_tx = NULL;
    struct json_object* s_json = json_tokener_parse(txJson.c_str());
    json_object* l_jobj_errors = json_object_new_array();
    int l_parse_result = dap_chain_tx_datum_from_json(s_json, NULL, l_jobj_errors, &s_tx, NULL, NULL);

    const char* l_errors = json_object_to_json_string(l_jobj_errors);
    if(l_errors && std::string(l_errors) != "[]")
    {
        dapWarning() << "[" LOG_TAG "::addTsdSection] datum warnings:" << l_errors;
    }

    if(l_parse_result == 0)
    {
        dapInfo() << "[" LOG_TAG "::addTsdSection] Successfully datum processing";
    }
    else
    {
        errorMessage = "Can't create datum from TX JSON";
        if(l_errors && std::string(l_errors) != "[]")
        {
            errorMessage += std::string(": ") + l_errors;
        }
        dapWarning() << "[" LOG_TAG "::addTsdSection]" << errorMessage;
        json_object_put(l_jobj_errors);
        return std::string();
    }

    for(int i = 0; i < tsdArray.size(); ++i)
    {
        DapJsonObject tsdItem = tsdArray.at(i).toObject();
        std::string dataStr = tsdItem.value("data").toString();
        int typeTsd = tsdItem.value("type_tsd").toInt(0);

        std::vector<char> dataBuf(dataStr.begin(), dataStr.end());
        dataBuf.push_back('\0');
        dap_chain_tx_tsd_t* l_tsd = dap_chain_datum_tx_item_tsd_create(
            dataBuf.data(), typeTsd, dataStr.size());
        dap_chain_datum_tx_add_item(&s_tx, l_tsd);
    }
    json_object* s_out_json = json_object_new_object();
    char* s_out = NULL;
    if(!dap_chain_net_tx_to_json(s_tx, s_out_json))
    {
        const char* s_out_buf = json_object_to_json_string_ext(s_out_json, JSON_C_TO_STRING_PRETTY);
        s_out = dap_strdup(s_out_buf);
        json_object_put(s_out_json);
    }

    dap_chain_datum_tx_delete(s_tx);
    json_object_put(l_jobj_errors);

    return s_out ? std::string(s_out) : std::string();
}

std::string DapAbstractTransactionCommand::addSignSection(const std::string& txJson,
                                                         const std::string& walletName,
                                                         std::string& errorMessage)
{
    DapJsonDocument doc = DapJsonDocument::fromJson(txJson);
    if(doc.hasError() || !doc.isObject())
    {
        errorMessage = "Invalid JSON";
        return std::string();
    }

    DapJsonObject obj = doc.object();
    if(!obj.contains("items") || !obj.value("items").isArray())
    {
        errorMessage = "JSON structure validation failed: missing 'items' field";
        return std::string();
    }

    DapJsonArray items = obj.value("items").toArray();
    DapJsonObject signItem;
    signItem.insert("type", DapJsonValue(std::string("sign")));
    signItem.insert("wallet", DapJsonValue(walletName));
    items.append(DapJsonValue(signItem));
    obj.insert("items", DapJsonValue(items));

    return DapJsonDocument(obj).toJson(true);
}

std::string DapAbstractTransactionCommand::signTx(const std::string& txJson,
                                                 const std::string& walletName,
                                                 const std::string& walletPath,
                                                 const std::string& network,
                                                 std::string& errorMessage)
{
    (void)network;
    dap_chain_datum_tx_t* s_tx = NULL;
    dap_enc_key_t* s_key = NULL;

    s_key = DapWalletInterface::getWalletKey(walletName, walletPath);
    if(!s_key)
    {
        errorMessage = "Failed to get wallet key for '" + walletName + "'";
        return std::string();
    }

    struct json_object* s_json = json_tokener_parse(txJson.c_str());
    json_object* l_jobj_errors = json_object_new_array();
    int l_parse_result = dap_chain_tx_datum_from_json(s_json, NULL, l_jobj_errors, &s_tx, NULL, NULL);

    // Log warnings from l_jobj_errors but do not treat them as fatal.
    // Warnings like "Sanity check error" from dap_chain_net_srv_stake_get_fee_validators
    // are expected when a_net is NULL (wallet client has no local chain data).
    const char* l_errors = json_object_to_json_string(l_jobj_errors);
    if(l_errors && std::string(l_errors) != "[]")
    {
        dapWarning() << "[" LOG_TAG "::signTx] datum warnings:" << l_errors;
    }

    if(l_parse_result == 0)
    {
        dapInfo() << "[" LOG_TAG "::signTx] Successfully datum processing";
    }
    else
    {
        errorMessage = "Can't create datum from TX JSON";
        if(l_errors && std::string(l_errors) != "[]")
        {
            errorMessage += std::string(": ") + l_errors;
        }
        dapWarning() << "[" LOG_TAG "::signTx]" << errorMessage;
        dap_enc_key_delete(s_key);
        json_object_put(l_jobj_errors);
        return std::string();
    }

    dap_chain_datum_tx_add_sign_item(&s_tx, s_key);
    dap_enc_key_delete(s_key);

    json_object* s_out_json = json_object_new_object();
    char* s_out = NULL;
    if(!dap_chain_net_tx_to_json(s_tx, s_out_json))
    {
        const char* s_out_buf = json_object_to_json_string_ext(s_out_json, JSON_C_TO_STRING_PRETTY);
        s_out = dap_strdup(s_out_buf);
        json_object_put(s_out_json);
    }

    dap_chain_datum_tx_delete(s_tx);
    json_object_put(l_jobj_errors);

    return s_out ? std::string(s_out) : std::string();
}

std::string DapAbstractTransactionCommand::sendTx(const std::string& json, const std::string& nodeUrl)
{
    std::map<std::string, std::string> mapReq;
    mapReq["method"] = "mempool_add";
    mapReq["arguments"] = json;

    return cellframe_node::getCellframeNodeInterface(nodeUrl)->nodeCommand_MAP(mapReq);
}

std::vector<std::string> DapAbstractTransactionCommand::getUrl(const std::string& sourceUrl)
{
    std::vector<std::string> result;
    auto getResultList = [](std::string str) -> std::vector<std::string>
    {
        str.erase(std::remove(str.begin(), str.end(), '['), str.end());
        str.erase(std::remove(str.begin(), str.end(), ']'), str.end());
        std::vector<std::string> urlList;
        size_t start = 0;
        size_t pos;
        while((pos = str.find(':')) != std::string::npos)
        {
            urlList.push_back(str.substr(start, pos - start));
            str = str.substr(pos + 1);
            start = 0;
        }
        urlList.push_back(str);
        int size = static_cast<int>(urlList.size());
        std::string url = (size == 1 || size == 2) ? urlList[0] : "";
        std::string port = "80";
        bool testNumber = true;
        if(size == 2)
        {
            try
            {
                size_t end;
                std::stoi(urlList[1], &end);
                testNumber = (end == urlList[1].size());
            }
            catch(...)
            {
                testNumber = false;
            }
        }
        if(size == 2 && !url.empty() && !urlList[1].empty() && testNumber)
        {
            port = urlList[1];
        }
        else if(size < 1 || size > 2 || url.empty() || (size == 2 && !testNumber))
        {
            return {"An unspecified url format"};
        }
        return {url, port};
    };

    if(sourceUrl == Dap::NodeMode::LOCAL_MODE)
    {
        std::string listenAddress = cellframe_node::getCellframeNodeInterface(sourceUrl)->configValue(
            "cellframe-node", "cli-server", "listen-address");
        if(listenAddress.empty())
        {
            return {"Node is not configured for TCP data exchange."};
        }
        result = getResultList(listenAddress);
    }
    else if(sourceUrl.empty())
    {
        return {"The node url is not specified."};
    }
    else
    {
        result = getResultList(sourceUrl);
    }
    return result;
}

std::string DapAbstractTransactionCommand::getJsonErrors(const std::string& json)
{
    DapJsonDocument objectDoc = DapJsonDocument::fromJson(json);
    if(objectDoc.hasError() || !objectDoc.isObject()) return std::string();
    DapJsonObject object = objectDoc.object();
    if(object.contains("errors") && object.value("errors").isArray())
    {
        DapJsonArray errorArray = object.value("errors").toArray();
        if(!errorArray.isEmpty())
        {
            DapJsonObject firstError = errorArray.at(0).toObject();
            std::string message = firstError.value("message").toString();
            int code = firstError.value("code").toInt(-1);
            return "Error code: " + std::to_string(code) + " message: " + message;
        }
    }
    return std::string();
}

std::string DapAbstractTransactionCommand::resolveIpFromName(const std::string& domainName)
{
#ifdef _WIN32
    struct addrinfo hints = {};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    struct addrinfo* res = nullptr;
    if(getaddrinfo(domainName.c_str(), nullptr, &hints, &res) != 0)
    {
        dapWarning() << "[" LOG_TAG "::resolveIpFromName] Error resolving:" << domainName;
        return domainName;
    }
    char ipStr[INET6_ADDRSTRLEN];
    std::string result = domainName;
    for(struct addrinfo* p = res; p != nullptr; p = p->ai_next)
    {
        void* addr = (p->ai_family == AF_INET)
            ? (void*)&((struct sockaddr_in*)p->ai_addr)->sin_addr
            : (void*)&((struct sockaddr_in6*)p->ai_addr)->sin6_addr;
        if(inet_ntop(p->ai_family, addr, ipStr, sizeof(ipStr)))
        {
            result = ipStr;
            break;
        }
    }
    freeaddrinfo(res);
    return result;
#else
    struct addrinfo hints = {};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    struct addrinfo* res = nullptr;
    if(getaddrinfo(domainName.c_str(), nullptr, &hints, &res) != 0)
    {
        dapWarning() << "[" LOG_TAG "::resolveIpFromName] Error resolving:" << domainName;
        return domainName;
    }
    char ipStr[INET6_ADDRSTRLEN];
    std::string result = domainName;
    for(struct addrinfo* p = res; p != nullptr; p = p->ai_next)
    {
        void* addr = (p->ai_family == AF_INET)
            ? (void*)&((struct sockaddr_in*)p->ai_addr)->sin_addr
            : (void*)&((struct sockaddr_in6*)p->ai_addr)->sin6_addr;
        if(inet_ntop(p->ai_family, addr, ipStr, sizeof(ipStr)))
        {
            result = ipStr;
            break;
        }
    }
    freeaddrinfo(res);
    return result;
#endif
}
