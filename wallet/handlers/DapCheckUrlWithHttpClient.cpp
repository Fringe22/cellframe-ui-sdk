#include "DapCheckUrlWithHttpClient.h"
#include "Factory/CommandRegistration.h"
#include "HttpClient.h"

#include <map>
#include <string>
#include <QEventLoop>
#include <QTimer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>

#define DEBUG qDebug() << "[DapCheckUrlWithHttpClient] "
#define WARNING qWarning() << "[DapCheckUrlWithHttpClient] "

DapCheckUrlWithHttpClient::DapCheckUrlWithHttpClient(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapCheckUrlWithHttpClient::createSuccessResponse(const QString &version) const
{
    QJsonObject resultObject;
    resultObject.insert(Dap::JsonKeys::LAST_VERSION, version);
    
    QJsonObject mainObject;
    mainObject.insert(Dap::JsonKeys::RESULT_KEY, resultObject);
    
    QJsonDocument resultDoc(mainObject);
    return resultDoc.toJson();
}

QVariant DapCheckUrlWithHttpClient::createErrorResponse(const QString &errorMessage) const
{
    QJsonObject mainObject;
    mainObject.insert(Dap::JsonKeys::ERROR_KEY, QJsonObject{{Dap::JsonKeys::MESSAGE, errorMessage}});
    WARNING << errorMessage;
    
    QJsonDocument resultDoc(mainObject);
    return resultDoc.toJson();
}

QString DapCheckUrlWithHttpClient::extractVersionFromUrl(const QString &url) const
{
    QRegularExpression versionRegex(R"([^/]+\.(deb|rpm|tar\.gz|zip|exe|AppImage|pkg|dmg|apk|ipa)$)");
    QRegularExpressionMatch versionMatch = versionRegex.match(url);
    
    if (versionMatch.hasMatch())
    {
        return versionMatch.captured(0);
    }
    
    return QString();
}

QVariant DapCheckUrlWithHttpClient::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    // Check if application is shutting down before starting HTTP request
    if (isShuttingDown())
    {
        WARNING << "Aborting request - application is shutting down";
        return createErrorResponse("Application is shutting down");
    }

    QVariantMap paramsMap = args.toMap();
    QString domainName = paramsMap.value(Dap::KeysParam::DOMAIN_NAME).toString();
    QString httpPath = paramsMap.value(Dap::KeysParam::PATH).toString();

    if (domainName.isEmpty())
        return createErrorResponse("The domain name is not specified");

    // Remove protocol prefix if present
    if (domainName.startsWith("http://"))
        domainName.remove(0, 7);
    else if (domainName.startsWith("https://"))
        domainName.remove(0, 8);

    // Set up HttpClient without auto-redirects to get Location header
    HttpClient client(domainName.toStdString(), 80); // Using HTTP port 80
    client.setAutoRedirect(false); // Disable auto-redirects to get Location header

    // Set up variables for response
    QEventLoop eventLoop;
    QByteArray responseData;
    QString locationUrl;
    int statusCode = 0;
    bool hasError = false;
    bool requestCompleted = false;

    // Response callback with headers - receives everything in one place
    auto responseCallback = [&](const void *data, size_t dataSize, 
                                const std::map<std::string, std::string> &headers, int status)
    {
        statusCode = status;
        DEBUG << "Response status code:" << status;

        if(data && dataSize > 0)
        {
            responseData = QByteArray(static_cast<const char *>(data), dataSize);
            DEBUG << "Response data size:" << dataSize;
        }

        // Extract Location header (case-insensitive)
        for(const auto &header : headers)
        {
            if(QString::fromStdString(header.first).toLower() == "location")
            {
                locationUrl = QString::fromStdString(header.second);
                DEBUG << "Found Location header:" << locationUrl;
                break;
            }
        }

        requestCompleted = true;
        eventLoop.quit();
    };

    // Error callback
    auto errorCallback = [&](int errorCode, const std::string &errorMsg)
    {
        WARNING << "HTTP error:" << errorCode << QString::fromStdString(errorMsg);
        hasError = true;
        requestCompleted = true;
        eventLoop.quit();
    };

    // Prepare headers
    std::map<std::string, std::string> headers;
    headers["Accept"] = "*/*";
    headers["User-Agent"] = "CellframeWallet/1.0";

    // Send GET request 
    DEBUG << "Sending GET request to" << domainName << httpPath;
    client.Get(httpPath.toStdString(), headers, responseCallback, errorCallback);

    // Add timeout timer (30 seconds for version check)
    QTimer timeoutTimer;
    timeoutTimer.setSingleShot(true);
    timeoutTimer.setInterval(30000);
    QObject::connect(&timeoutTimer, &QTimer::timeout, &eventLoop, [&]()
    {
        if (!requestCompleted)
        {
            WARNING << "Request timeout after 30 seconds";
            hasError = true;
            requestCompleted = true;
            eventLoop.quit();
        }
    });
    timeoutTimer.start();

    // Add shutdown checker timer (checks every 100ms)
    QTimer shutdownChecker;
    shutdownChecker.setInterval(100);
    QObject::connect(&shutdownChecker, &QTimer::timeout, &eventLoop, [&, this]()
    {
        if (isShuttingDown() && !requestCompleted)
        {
            WARNING << "Aborting request due to application shutdown";
            hasError = true;
            requestCompleted = true;
            eventLoop.quit();
        }
    });
    shutdownChecker.start();

    // Wait for request to complete
    eventLoop.exec();

    // Stop timers
    timeoutTimer.stop();
    shutdownChecker.stop();

    // Check for errors
    if (hasError)
    {
        return createErrorResponse("Error occurred during request");
    }

    QString sourceUrl;
    QString sourceType;

    // Determine source URL based on response type
    if (statusCode >= 301 && statusCode <= 308)
    {
        // Redirect response - use Location header
        if (locationUrl.isEmpty())
        {
            return createErrorResponse("Redirect response but no Location header found");
        }
        sourceUrl = locationUrl;
        sourceType = "Location header";
        DEBUG << "Processing redirect URL:" << locationUrl;
    }
    else if (statusCode == 200)
    {
        // Direct response - use response body
        sourceUrl = QString::fromUtf8(responseData);
        sourceType = "response body";
        DEBUG << "Processing direct response";
    }
    else
    {
        return createErrorResponse(QString("Unexpected status code: %1").arg(statusCode));
    }

    // Extract version from the source URL
    QString version = extractVersionFromUrl(sourceUrl);
    if (version.isEmpty())
    {
        return createErrorResponse(QString("Invalid version format in %1").arg(sourceType));
    }

    DEBUG << "Found version from" << sourceType << ":" << version;
    return createSuccessResponse(version);
}

REGISTER_COMMAND_READ(DapCheckUrlWithHttpClient, "general")
