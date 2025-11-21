#include "DapNodeInstallManager.h"
#include <QPointer>
#include <QUrl>
#include <QEventLoop>
#include <QElapsedTimer>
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
    
    qDebug() << "[DapNodeInstallManager] Platform:" << m_os;
    qDebug() << "[DapNodeInstallManager] Base URL:" << m_baseUrl;
    qDebug() << "[DapNodeInstallManager] Build path:" << m_build;
    qDebug() << "[DapNodeInstallManager] Label:" << m_labelUrlFile;
    qDebug() << "[DapNodeInstallManager] Suffix:" << m_suffix;
    qDebug() << "[DapNodeInstallManager] Full URL:" << m_url.toString();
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
    QStringList versionParts = ver.split('-');
    if (!versionParts.isEmpty()) {
        QString versionStr = versionParts[0];
        QStringList majorMinor = versionStr.split('.');
        if (majorMinor.size() >= 2) {
            int major = majorMinor[0].toInt();
            int minor = majorMinor[1].toInt();
            
            if (major < 5 || (major == 5 && minor < 6)) {
                labelUrlFile = "-amd64-signed";
                qDebug() << "[DapNodeInstallManager] Using legacy naming for version" << ver << ":" << labelUrlFile;
            } else {
                labelUrlFile = "-universal-signed";
                qDebug() << "[DapNodeInstallManager] Using universal naming for version" << ver << ":" << labelUrlFile;
            }
        }
    }
#endif
    
    // Generate URL with HTTP for HEAD check
    QString httpUrl = QString("%1/cellframe-node-%2%3%4").arg(m_baseUrl).arg(ver).arg(labelUrlFile).arg(m_suffix);
    
    // Convert to HTTPS for browser download
    QString httpsUrl = httpUrl;
    httpsUrl.replace("http://", "https://");
    
    qDebug() << "[DapNodeInstallManager] Generated URL for version" << ver << ":" << httpsUrl;
    return httpsUrl;
}

void DapNodeInstallManager::checkUpdateNode(const QString& url)
{
    (void)QtConcurrent::run([this, url]
    {
        QUrl urlObj(PUB_URL);
        QString host = urlObj.host();
        int port = urlObj.port(urlObj.scheme() == "https" ? 443 : 80);

        HttpClient cli(host, port);
        cli.setAutoRedirect(false);

        QEventLoop eventLoop;
        bool requestSuccess = false;
        QString locationHeader;
        
        QTimer timeoutTimer;
        timeoutTimer.setSingleShot(true);
        QObject::connect(&timeoutTimer, &QTimer::timeout, [&]() {
            qWarning() << "DapNodeInstallManager: HEAD request timed out after 10 seconds for URL:" << url;
            eventLoop.quit();
        });
        
        QElapsedTimer elapsedTimer;
        elapsedTimer.start();

        QUrl fullUrl(url);
        QString requestPath = fullUrl.path();
        
        timeoutTimer.start(10000);
        
        cli.Head(requestPath, QMap<QString, QString>(),
            [&](const void *data, size_t dataSize, const QMap<QString, QString> &headers, int statusCode) {
                Q_UNUSED(data)
                Q_UNUSED(dataSize)
                
                timeoutTimer.stop();
                
                if (statusCode == 200 || statusCode == 301 || statusCode == 308) {
                    if (statusCode == 200) {
                        locationHeader = requestPath;
                        requestSuccess = true;
                    }
                    else if (headers.contains("Location")) {
                        locationHeader = headers["Location"];
                        if (!locationHeader.isEmpty()) {
                            requestSuccess = true;
                        } else {
                            qWarning() << "DapNodeInstallManager: Empty Location header in redirect response for URL:" << url;
                        }
                    } else {
                        qWarning() << "DapNodeInstallManager: No Location header for redirect status" << statusCode << "URL:" << url;
                    }
                } else {
                    qWarning() << "DapNodeInstallManager: Unexpected status code" << statusCode << "for URL:" << url;
                }
                
                eventLoop.quit();
            },
            [&](int errorCode, const QString &errorMsg) {
                timeoutTimer.stop();
                qWarning() << "DapNodeInstallManager: HEAD request failed - Code:" << errorCode << "Message:" << errorMsg << "URL:" << url;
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
