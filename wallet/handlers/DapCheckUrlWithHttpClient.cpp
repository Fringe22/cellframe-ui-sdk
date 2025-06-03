#include "DapCheckUrlWithHttpClient.h"
#include "handlers/Factory/DapWorkerFactory.h"
#include "httpclient/HttpClient.h"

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

QVariant DapCheckUrlWithHttpClient::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    QString domainName = paramsMap.value(Dap::KeysParam::DOMAIN_NAME).toString();
    QString httpPath = paramsMap.value(Dap::KeysParam::PATH).toString();

    auto getError = [](const QString &errorMessage) -> QVariant
    {
        QJsonObject mainObject;
        mainObject.insert(Dap::JsonKeys::ERROR_KEY, QJsonObject{{Dap::JsonKeys::MESSAGE, errorMessage}});
        WARNING << errorMessage;
        QJsonDocument resultDoc;

        resultDoc.setObject(mainObject);
        return resultDoc.toJson();
    };

    if (domainName.isEmpty())
        return getError("The domain name is not specified");

    // Remove protocol prefix if present
    if (domainName.startsWith("http://"))
        domainName.remove(0, 7);
    else if (domainName.startsWith("https://"))
        domainName.remove(0, 8);

    // Set up HttpClient
    HttpClient client(domainName, 80); // Using HTTP port 80
    client.setAutoRedirect(false);     // Handle redirects manually to extract Location header

    // Set up variables for response
    QEventLoop eventLoop;
    QByteArray responseData;
    int statusCode = 0;
    QString location;
    bool hasError = false;
    bool requestCompleted = false;

    // Response callback with headers support
    auto responseCallback = [&](const void *data, size_t dataSize, const QMap<QString, QString> &headers, int status)
    {
        statusCode = status;

        // Check for redirect status codes
        if (status == 301 || status == 302 || status == 307 || status == 308)
        {
            DEBUG << "Received redirect status code:" << status;

            // Extract Location header from response headers
            if (headers.contains("Location"))
            {
                location = headers["Location"];
                DEBUG << "Found Location header:" << location;
            }
            else if (headers.contains("location"))
            {
                location = headers["location"];
                DEBUG << "Found location header:" << location;
            }
            else
            {
                DEBUG << "Location header not found in response";
                // Fallback: try to extract from case-insensitive search
                for (auto it = headers.begin(); it != headers.end(); ++it)
                {
                    if (it.key().toLower() == "location")
                    {
                        location = it.value();
                        DEBUG << "Found location header (case-insensitive):" << location;
                        break;
                    }
                }
            }
        }

        if (data && dataSize > 0)
        {
            responseData = QByteArray(static_cast<const char *>(data), dataSize);
            DEBUG << "Response data size:" << dataSize;
        }

        requestCompleted = true;
        eventLoop.quit();
    };

    // Error callback
    auto errorCallback = [&](int errorCode, const QString &errorMsg)
    {
        WARNING << "HTTP error:" << errorCode << errorMsg;
        hasError = true;
        requestCompleted = true;
        eventLoop.quit();
    };

    // Prepare headers
    QMap<QString, QString> headers;
    headers["Accept"] = "*/*";
    headers["User-Agent"] = "CellframeWallet/1.0";

    // Send GET request with headers support
    DEBUG << "Sending GET request to" << domainName << httpPath;
    client.GetWithHeaders(httpPath, headers, responseCallback, errorCallback);

    // Set timeout
    QTimer::singleShot(10000, &eventLoop, [&]()
                       {
        if (!requestCompleted) {
            WARNING << "Request timeout";
            hasError = true;
            eventLoop.quit();
        } });

    // Wait for request to complete
    eventLoop.exec();

    // Check for errors
    if (hasError)
    {
        return getError("Error occurred during request");
    }

    // Check status code
    if (statusCode != 200 && statusCode != 301)
    {
        return getError(QString("Bad status code: %1").arg(statusCode));
    }

    // Process response
    QJsonObject resultObject;

    // Handle redirect or direct response
    if (statusCode == 301)
    {
        // Location header should already be extracted from response headers
        if (location.isEmpty())
        {
            return getError("Error: 'Location' header is missing");
        }
    }
    else
    {
        // No redirect - try to extract version info directly from response
        location = QString::fromUtf8(responseData);
    }

    // Extract version from location
    QRegularExpression versionRegex(R"([^/]+\.(deb|rpm|tar\.gz|zip|exe|AppImage|pkg|dmg|apk)$)");
    QRegularExpressionMatch versionMatch = versionRegex.match(location);

    if (versionMatch.hasMatch())
    {
        resultObject.insert(Dap::JsonKeys::LAST_VERSION, versionMatch.captured(0));
        DEBUG << "Found version:" << versionMatch.captured(0);
    }
    else
    {
        return getError("Invalid version format");
    }

    // Return result
    QJsonObject mainObject;
    QJsonDocument resultDoc;
    mainObject.insert(Dap::JsonKeys::RESULT_KEY, resultObject);
    resultDoc.setObject(mainObject);
    return resultDoc.toJson();
}
