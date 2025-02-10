#include "DapNodeInstallManager.h"
#include <QPointer>

DapNodeInstallManager::DapNodeInstallManager(QObject *parent)
    : QObject(parent)
    , m_manager(new QNetworkAccessManager())
{
    m_manager->moveToThread(thread());
    QString branch = "master";

    QString procArch = QSysInfo::currentCpuArchitecture();
    QString latest = "latest-"+procArch;
    if(procArch == "x86_64")
        latest = "latest-amd64";


#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)

    m_url = QUrl(QString("https://pub.cellframe.net/linux/cellframe-node/%1/%2/").arg(branch).arg(latest));
    m_suffix =  QString(".deb");
    m_labelUrlFile = "-amd64";
    m_baseUrl = QString("https://pub.cellframe.net/linux/cellframe-node/%1").arg(branch);

#elif defined (Q_OS_MACOS)

    m_url = QUrl(QString("https://pub.cellframe.net/macos/cellframe-node/%1/%2/").arg(branch).arg(latest));//todo: need branch
    m_suffix =  QString(".pkg");
    m_labelUrlFile = "-amd64-signed";
    m_baseUrl = QString("https://pub.cellframe.net/macos/cellframe-node/%1").arg(branch);

#elif defined (Q_OS_WIN)

    m_url = QUrl(QString("https://pub.cellframe.net/windows/cellframe-node/%1/%2/").arg(branch).arg(latest)); //todo: need branch
    m_suffix =  QString(".exe");
    m_labelUrlFile = "-installer";
    m_baseUrl = QString("https://pub.cellframe.net/windows/cellframe-node/%1").arg(branch);

#elif defined Q_OS_ANDROID
    m_url = QUrl("");
    m_suffix =  QString(".apk");
    m_labelUrlFile = "";
    m_baseUrl = QString("");
    qDebug()<<"No pack for platform";
#else
    m_url = QUrl("");
    m_baseUrl = QString("");
    m_labelUrlFile = "";
    qDebug()<<"No pack for platform";
#endif
}

DapNodeInstallManager::~DapNodeInstallManager()
{
    disconnect();
    if(m_requestTimer) delete m_requestTimer;
    m_manager->deleteLater();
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

    connect(m_manager, &QNetworkAccessManager::finished, this, &DapNodeInstallManager::replySlot);

    m_manager->get(QNetworkRequest(QUrl(url)));
}

void DapNodeInstallManager::timeoutSlot()
{
    qDebug() << "[Test url] [Timeout] Request timed out.";
    emit singnalReadyUpdateToNode(false);
    m_manager->disconnect();
}
void DapNodeInstallManager::replySlot(QNetworkReply *reply)
{
    m_requestTimer->stop();
    qDebug() << "[Test url] [onGetFileName] ";
    if(!reply)
    {
        emit singnalReadyUpdateToNode(false);
        return;
    }
    auto url = reply->url();
    auto state = reply->error();
    if (state == QNetworkReply::NoError
        || state == QNetworkReply::ContentNotFoundError)
    {
        qDebug() << "[Test url] Check url, no errors. URL: " << url;
        QByteArray content = reply->readAll();
        QTextCodec *codec = QTextCodec::codecForName("utf8");
        QString str = codec->toUnicode(content.data());
        QRegExp rw("[\\w+\\s+-\\.]+" + m_suffix);

        rw.indexIn(str);
        m_fileName = rw.cap(0);

        emit singnalReadyUpdateToNode(true);
    }
    else
    {
        qDebug() << "[Test url] Check url, Have a error. URL: " << url;
        qWarning()<<reply->errorString();
        m_fileName = "";

        emit singnalReadyUpdateToNode(false);
    }
    reply->deleteLater();
}
