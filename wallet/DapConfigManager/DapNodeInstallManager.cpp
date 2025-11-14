#include "DapNodeInstallManager.h"
#include <QPointer>
#include <QUrl>
#include <QEventLoop>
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
    m_baseUrl = QString(PUB_URL_DOWNLOAD + "/linux/cellframe-node/%1").arg(branch);

#elif defined (Q_OS_MACOS)
    m_os = "/macos";
    m_suffix =  QString(".pkg");
    m_labelUrlFile = "-universal-signed";
    m_baseUrl = QString(PUB_URL_DOWNLOAD + "/macos/cellframe-node/%1").arg(branch);

#elif defined (Q_OS_WIN)
    m_os = "/windows";
    m_suffix =  QString(".exe");
    m_labelUrlFile = "-installer";
    m_baseUrl = QString(PUB_URL_DOWNLOAD + "/windows/cellframe-node/%1").arg(branch);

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
    if(m_requestTimer) delete m_requestTimer;
}

QString DapNodeInstallManager::getUrlForDownload()
{
    return m_url.toString();
}

QString DapNodeInstallManager::getUrl(const QString& ver)
{
    QString url = QString("%1/cellframe-node-%2%3%4").arg(m_baseUrl).arg(ver).arg(m_labelUrlFile).arg(m_suffix);
    qDebug() << "[DapNodeInstallManager] Generated URL for version" << ver << ":" << url;
    return url;
}

void DapNodeInstallManager::checkUpdateNode(const QString& url)
{
    qDebug() << "[Test url] Try check url. URL: " << url;
    
    if (m_requestTimer) {
        m_requestTimer->stop();
        delete m_requestTimer;
        m_requestTimer = nullptr;
    }
    
    m_requestTimer = new QTimer(this);
    m_requestTimer->setSingleShot(true);
    connect(m_requestTimer, &QTimer::timeout, this, &DapNodeInstallManager::timeoutSlot);

    m_requestTimer->start(TIMEOUT_CHECK_URL);

    (void)QtConcurrent::run([this, url]
    {
        QUrl urlObj(PUB_URL);
        QString host = urlObj.host();
        int port = urlObj.port(urlObj.scheme() == "https" ? 443 : 80);

        HttpClient cli(host, port);
        cli.setAutoRedirect(false);

        QEventLoop eventLoop;
        bool requestCompleted = false;
        bool requestSuccess = false;
        QString locationHeader;

        QUrl fullUrl(url);
        QString requestPath = fullUrl.path();
        
        qDebug() << "[Test url] Checking path:" << requestPath;
        
        cli.Get(requestPath, QMap<QString, QString>(),
            [&](const void *data, size_t dataSize, const QMap<QString, QString> &headers, int statusCode) {
                Q_UNUSED(data)
                Q_UNUSED(dataSize)
                
                if (statusCode == 200 || statusCode == 301 || statusCode == 308) {
                    if (statusCode == 200) {
                        locationHeader = requestPath;
                        qDebug() << "[Test url] Check url, direct access (200 OK). Path:" << requestPath;
                        requestSuccess = true;
                    }
                    else if (headers.contains("Location")) {
                        locationHeader = headers["Location"];
                        if (!locationHeader.isEmpty()) {
                            qDebug() << "[Test url] Check url, no errors. Status:" << statusCode << "Location:" << locationHeader;
                            requestSuccess = true;
                        } else {
                            qDebug() << "[Test url] Check url, Have a error. URL: " << url;
                            qWarning() << "Location is empty";
                        }
                    } else {
                        qDebug() << "[Test url] Check url, no Location header found. URL: " << url;
                    }
                } else {
                    qDebug() << "[Test url] Check url, unexpected status:" << statusCode << "URL:" << url;
                }
                
                requestCompleted = true;
                eventLoop.quit();
            },
            [&](int errorCode, const QString &errorMsg) {
                qDebug() << "[Test url] Check url, Have a error. URL: " << url;
                qWarning() << "HttpClient error:" << errorCode << errorMsg;
                requestCompleted = true;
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

void DapNodeInstallManager::timeoutSlot()
{
    qDebug() << "[Test url] [Timeout] Request timed out.";
    emit singnalReadyUpdateToNode(false);
}

void DapNodeInstallManager::replySlot(QString location)
{
    m_requestTimer->stop();

    QRegularExpression rw(R"([^/]+\.(deb|rpm|tar\.gz|zip|exe|AppImage|pkg|dmg|apk)$)");

    QRegularExpressionMatch match = rw.match(location);
    m_fileName = match.captured(0);
    
    qDebug() << "[Test url] Extracted filename:" << m_fileName << "from location:" << location;

    emit singnalReadyUpdateToNode(true);
}
