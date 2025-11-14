#ifndef DAPNODEINSTALLMANAGER_H
#define DAPNODEINSTALLMANAGER_H

#include <QObject>
#include <QDebug>
#include <QRegularExpression>
#include <QTimer>
#include <QTextCodec>
#include <QtConcurrent/QtConcurrent>

class DapNodeInstallManager: public QObject
{
    Q_OBJECT
public:
    explicit DapNodeInstallManager(QObject *parent = nullptr);
    ~DapNodeInstallManager();

    void checkUpdateNode(const QString &link);
    QString getUrlForDownload();
    QString getUrl(const QString& ver);

signals:
    void singnalReadyUpdateToNode(bool ready);
private slots:
    void timeoutSlot();
    void replySlot(QString location);
private:
    const QString PUB_URL = "http://pub.cellframe.net";          // HTTP for checking (DAP SDK compatibility)
    const QString PUB_URL_DOWNLOAD = "https://pub.cellframe.net"; // HTTPS for downloading (security)
    const QString PRODUCT = "/cellframe-node";

    QTimer *m_requestTimer = nullptr;
    QUrl m_url;
    QString m_baseUrl;
    QString m_labelUrlFile;
    QString m_os;
    QString m_build;

    //#ifdef __x86_64__
    //    QString m_latest{"latest-amd64"};
    //#else
    //    QString m_latest{"latest-arm64"};
    //#endif

    QString m_fileName, m_suffix;

    const int TIMEOUT_CHECK_URL = 30000;
};

#endif // DAPNODEINSTALLMANAGER_H
