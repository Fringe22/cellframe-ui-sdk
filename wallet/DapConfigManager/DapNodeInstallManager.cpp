#include "DapNodeInstallManager.h"
#include <QPointer>
#include "httplib.h"

DapNodeInstallManager::DapNodeInstallManager(QObject *parent)
    : QObject(parent)
{
    QString branch = "master";

    QString latest;
#if defined (Q_OS_MACOS)
    latest = "latest-amd64";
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
    m_labelUrlFile = "-amd64-signed";
            m_baseUrl = QString("http://pub.cellframe.net/macos/cellframe-node/%1").arg(branch);

#elif defined (Q_OS_WIN)
    m_os = "/windows";
    m_suffix =  QString(".exe");
    m_labelUrlFile = "-installer";
            m_baseUrl = QString("http://pub.cellframe.net/windows/cellframe-node/%1").arg(branch);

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
    m_url = QUrl(QString(PUB_URL + m_os + PRODUCT + m_build));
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
    return QString("%1/cellframe-node-%2%3%4").arg(m_baseUrl).arg(ver).arg(m_labelUrlFile).arg(m_suffix);
}

void DapNodeInstallManager::checkUpdateNode(const QString& url)
{
    qDebug() << "[Test url] Try check url. URL: " << url;
    m_requestTimer = new QTimer(this);
    m_requestTimer->setSingleShot(true);
    connect(m_requestTimer, &QTimer::timeout, this, &DapNodeInstallManager::timeoutSlot);

    m_requestTimer->start(TIMEOUT_CHECK_URL);

    (void)QtConcurrent::run([this, url]
    {
        httplib::Client cli(PUB_URL.toStdString());
        cli.enable_server_certificate_verification(false); //Disable ssl verify

        if (auto res = cli.Get(QString(m_os + PRODUCT + m_build).toStdString()))
        {
            if (res->status == httplib::StatusCode::OK_200 || res->status == httplib::StatusCode::MovedPermanently_301)
            {
                if(res->has_header("Location"))
                {
                    QString location = QString::fromStdString(res->get_header_value("Location"));
                    if(!location.isEmpty())
                    {
                        qDebug() << "[Test url] Check url, no errors. URL: " << url;
                        replySlot(location);
                    }
                    else
                    {
                        qDebug() << "[Test url] Check url, Have a error. URL: " << url;
                        qWarning()<<"Location is empty";
                        emit singnalReadyUpdateToNode(false);
                        m_fileName = "";
                    }
                }
            }
        }
        else
        {
            auto err = res.error();
            qDebug() << "[Test url] Check url, Have a error. URL: " << url;
            qWarning()<<QString::fromStdString(httplib::to_string(err));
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

    emit singnalReadyUpdateToNode(true);
}
