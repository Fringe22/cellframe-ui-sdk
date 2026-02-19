#include "DapCheckUrlWithHttpClient.h"
#include "Factory/CommandRegistration.h"
#include "HttpClient.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#include <map>
#include <string>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <regex>
#include <algorithm>
#include <cctype>

#define LOG_TAG "DapCheckUrlWithHttpClient"

DapCheckUrlWithHttpClient::DapCheckUrlWithHttpClient(const std::string& asServicename)
    : DapAbstractCommand(asServicename)
{
}

DapJsonValue DapCheckUrlWithHttpClient::createSuccessResponse(const std::string& version) const
{
    DapJsonObject resultObject;
    resultObject.insert(Dap::JsonKeys::LAST_VERSION, DapJsonValue(version));

    DapJsonObject mainObject;
    mainObject.insert(RESULT_KEY, DapJsonValue(resultObject));

    return DapJsonValue(mainObject);
}

DapJsonValue DapCheckUrlWithHttpClient::createErrorResponse(const std::string& errorMessage) const
{
    dapWarning() << "[" << LOG_TAG << "]" << errorMessage;

    DapJsonObject errorObj;
    errorObj.insert(Dap::JsonKeys::MESSAGE, DapJsonValue(errorMessage));

    DapJsonObject mainObject;
    mainObject.insert(ERROR_KEY, DapJsonValue(errorObj));

    return DapJsonValue(mainObject);
}

std::string DapCheckUrlWithHttpClient::extractVersionFromUrl(const std::string& url) const
{
    // Match filename with extensions: deb, rpm, tar.gz, zip, exe, AppImage, pkg, dmg, apk, ipa
    std::regex versionRegex(R"([^/]+\.(deb|rpm|tar\.gz|zip|exe|AppImage|pkg|dmg|apk|ipa)$)");
    std::smatch versionMatch;

    if(std::regex_search(url, versionMatch, versionRegex))
    {
        return versionMatch.str(0);
    }

    return std::string();
}

DapJsonValue DapCheckUrlWithHttpClient::executeCommand(const DapJsonObject& params)
{
    if(isShuttingDown())
    {
        dapWarning() << "[" << LOG_TAG << "] Aborting request - application is shutting down";
        return createErrorResponse("Application is shutting down");
    }

    std::string domainName = params.value(Dap::KeysParam::DOMAIN_NAME).toString();
    std::string httpPath = params.value(Dap::KeysParam::PATH).toString();

    if(domainName.empty())
    {
        return createErrorResponse("The domain name is not specified");
    }

    // Remove protocol prefix if present
    if(domainName.compare(0, 7, "http://") == 0)
    {
        domainName = domainName.substr(7);
    }
    else if(domainName.compare(0, 8, "https://") == 0)
    {
        domainName = domainName.substr(8);
    }

    HttpClient client(domainName, 80);
    client.setAutoRedirect(false);

    std::string responseData;
    std::string locationUrl;
    int statusCode = 0;
    bool hasError = false;
    bool requestCompleted = false;
    std::mutex mutex;
    std::condition_variable cv;

    auto responseCallback = [&](const void* data, size_t dataSize,
                               const std::map<std::string, std::string>& headers, int status)
    {
        std::lock_guard<std::mutex> lock(mutex);
        statusCode = status;

        if(data && dataSize > 0)
        {
            responseData = std::string(static_cast<const char*>(data), dataSize);
        }

        for(const auto& header : headers)
        {
            std::string keyLower = header.first;
            std::transform(keyLower.begin(), keyLower.end(), keyLower.begin(),
                [](unsigned char c) { return std::tolower(c); });
            if(keyLower == "location")
            {
                locationUrl = header.second;
                break;
            }
        }

        requestCompleted = true;
        cv.notify_one();
    };

    auto errorCallback = [&](int errorCode, const std::string& errorMsg)
    {
        std::lock_guard<std::mutex> lock(mutex);
        dapWarning() << "[" << LOG_TAG << "] HTTP error:" << errorCode << errorMsg;
        hasError = true;
        requestCompleted = true;
        cv.notify_one();
    };

    std::map<std::string, std::string> headers;
    headers["Accept"] = "*/*";
    headers["User-Agent"] = "CellframeWallet/1.0";

    dapDebug() << "[" << LOG_TAG << "] Sending GET request to" << domainName << httpPath;
    client.Get(httpPath, headers, responseCallback, errorCallback);

    {
        std::unique_lock<std::mutex> lock(mutex);
        bool completed = cv.wait_for(lock, std::chrono::seconds(30),
            [&]() { return requestCompleted || isShuttingDown(); });

        if(!completed && !requestCompleted)
        {
            if(isShuttingDown())
            {
                dapWarning() << "[" << LOG_TAG << "] Aborting request due to application shutdown";
            }
            else
            {
                dapWarning() << "[" << LOG_TAG << "] Request timeout after 30 seconds";
            }
            hasError = true;
        }
    }

    if(hasError)
    {
        return createErrorResponse("Error occurred during request");
    }

    std::string sourceUrl;
    std::string sourceType;

    if(statusCode >= 301 && statusCode <= 308)
    {
        if(locationUrl.empty())
        {
            return createErrorResponse("Redirect response but no Location header found");
        }
        sourceUrl = locationUrl;
        sourceType = "Location header";
    }
    else if(statusCode == 200)
    {
        sourceUrl = responseData;
        sourceType = "response body";
    }
    else
    {
        return createErrorResponse("Unexpected status code: " + std::to_string(statusCode));
    }

    std::string version = extractVersionFromUrl(sourceUrl);
    if(version.empty())
    {
        return createErrorResponse("Invalid version format in " + sourceType);
    }

    return createSuccessResponse(version);
}

REGISTER_COMMAND_READ(DapCheckUrlWithHttpClient, "general")
