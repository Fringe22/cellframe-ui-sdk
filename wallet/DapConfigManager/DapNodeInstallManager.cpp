#include "DapNodeInstallManager.h"
#include <QMetaObject>
#include <QTimer>
#include <atomic>
#include <map>
#include <string>
#include "HttpClient.h"

DapNodeInstallManager::DapNodeInstallManager(QObject *parent)
    : QObject(parent)
{
    QString branch = "master";

    QString latest;
#if defined (Q_OS_MACOS)
    latest = "latest.universal";
#else
    QString procArch = QSysInfo::currentCpuArchitecture();
    latest = "latest-"+procArch;
    if(procArch == "x86_64")
        latest = "latest-amd64";
#endif



#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)

    m_os = "/linux";
    m_suffix =  QString(".deb");
    m_labelUrlFile = "-amd64";
    m_baseUrl = QString(PUB_URL + "/linux/cellframe-node/%1").arg(branch);

#elif defined (Q_OS_MACOS)
    m_os = "/macos";
    m_suffix =  QString(".pkg");
    m_labelUrlFile = "-universal-signed";
    m_baseUrl = QString(PUB_URL + "/macos/cellframe-node/%1").arg(branch);

#elif defined (Q_OS_WIN)
    m_os = "/windows";
    m_suffix =  QString(".exe");
    m_labelUrlFile = "-installer";
    m_baseUrl = QString(PUB_URL + "/windows/cellframe-node/%1").arg(branch);

#elif defined Q_OS_ANDROID
    m_url = QUrl("");
    m_os = "/android";
    m_suffix =  QString(".apk");
    m_labelUrlFile = "";
    m_baseUrl = QString("");
    qDebug()<<"No pack for platform";
#else
    m_url = QUrl("");
    m_os = "";
    m_baseUrl = QString("");
    m_labelUrlFile = "";
    qDebug()<<"No pack for platform";
#endif

    m_build = QString("/%1/%2").arg(branch).arg(latest);
    m_url = QUrl(QString(PUB_URL_DOWNLOAD + m_os + PRODUCT + m_build));  // Use HTTPS for download
    
    qDebug() << "[DapNodeInstallManager] Initialized - Platform:" << m_os 
             << "Base URL:" << m_baseUrl << "Build:" << m_build 
             << "Label:" << m_labelUrlFile << "Suffix:" << m_suffix 
             << "Full URL:" << m_url.toString();
}

DapNodeInstallManager::~DapNodeInstallManager()
{
    disconnect();
}

QString DapNodeInstallManager::getUrlForDownload()
{
    return m_url.toString();
}

QString DapNodeInstallManager::getUrl(const QString& ver)
{
    QString labelUrlFile = m_labelUrlFile;
    
#if defined(Q_OS_MACOS)
    labelUrlFile = "-universal-signed";
#endif
    
    QString httpUrl = QString("%1/cellframe-node-%2%3%4").arg(m_baseUrl).arg(ver).arg(labelUrlFile).arg(m_suffix);
    
    QString httpsUrl = httpUrl;
    httpsUrl.replace("http://", "https://");
    
    qDebug() << "[DapNodeInstallManager] Generated URL for version" << ver << ":" << httpsUrl;
    return httpsUrl;
}

void DapNodeInstallManager::checkUpdateNode(const QString& url)
{
    qDebug() << "[Test url] Try check url. URL: " << url;
    
    (void)QtConcurrent::run([this, url]
    {
        QUrl urlObj(PUB_URL);
        QString host = urlObj.host();
        int port = urlObj.port(urlObj.scheme() == "https" ? 443 : 80);

        HttpClient cli(host.toStdString(), static_cast<uint16_t>(port));
        cli.setAutoRedirect(false);

        QEventLoop eventLoop;
        bool requestSuccess = false;
        QString locationHeader;
        std::atomic<bool> requestCompleted{false};
        
        QTimer timeoutTimer;
        timeoutTimer.setSingleShot(true);
        QObject::connect(&timeoutTimer, &QTimer::timeout, [&]()
        {
            if(!requestCompleted.load())
            {
                qWarning() << "DapNodeInstallManager: HEAD request timed out after 10 seconds for URL:" << url;
                requestCompleted = true;
                eventLoop.quit();
            }
        });
        
        QElapsedTimer elapsedTimer;
        elapsedTimer.start();

        QUrl fullUrl(url);
        QString requestPath = fullUrl.path();
        
        timeoutTimer.start(10000);
        
        cli.Head(requestPath.toStdString(), std::map<std::string, std::string>(),
            [&](const void *data, size_t dataSize, const std::map<std::string, std::string> &headers, int statusCode)
            {
                Q_UNUSED(data)
                Q_UNUSED(dataSize)

                if(requestCompleted.exchange(true))
                {
                    return;
                }

                QMetaObject::invokeMethod(&timeoutTimer, "stop", Qt::QueuedConnection);

                if(statusCode == 200 || statusCode == 301 || statusCode == 308)
                {
                    if(statusCode == 200)
                    {
                        locationHeader = requestPath;
                        requestSuccess = true;
                    }
                    else
                    {
                        QString locValue;
                        bool foundLocation = false;
                        for(const auto& p : headers)
                        {
                            if(QString::fromStdString(p.first).toLower() == "location")
                            {
                                locValue = QString::fromStdString(p.second);
                                foundLocation = true;
                                break;
                            }
                        }
                        if(foundLocation)
                        {
                            if(!locValue.isEmpty())
                            {
                                locationHeader = locValue;
                                requestSuccess = true;
                            }
                            else
                            {
                                qWarning() << "DapNodeInstallManager: Empty Location header in redirect response for URL:" << url;
                            }
                        }
                        else
                        {
                            qWarning() << "DapNodeInstallManager: No Location header for redirect status" << statusCode << "URL:" << url;
                        }
                    }
                }
                else
                {
                    qWarning() << "DapNodeInstallManager: Unexpected status code" << statusCode << "for URL:" << url;
                }

                eventLoop.quit();
            },
            [&](int errorCode, const std::string &errorMsg)
            {
                if(requestCompleted.exchange(true))
                {
                    return;
                }

                QMetaObject::invokeMethod(&timeoutTimer, "stop", Qt::QueuedConnection);
                qWarning() << "DapNodeInstallManager: HEAD request failed - Code:" << errorCode << "Message:" << QString::fromStdString(errorMsg) << "URL:" << url;
                eventLoop.quit();
            });

        eventLoop.exec();
        
        if (requestSuccess) {
            replySlot(locationHeader);
        } else {
            m_fileName = "";
            emit singnalReadyUpdateToNode(false);
        }
    });
}

void DapNodeInstallManager::replySlot(QString location)
{
    QRegularExpression rw(R"([^/]+\.(deb|rpm|tar\.gz|zip|exe|AppImage|pkg|dmg|apk)$)");

    QRegularExpressionMatch match = rw.match(location);
    m_fileName = match.captured(0);
    

    emit singnalReadyUpdateToNode(true);
}
