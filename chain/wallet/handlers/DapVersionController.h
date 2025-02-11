#ifndef DAPVERSIONCONTROLLER_H
#define DAPVERSIONCONTROLLER_H

#include <QObject>
#include <QProcess>
#include <QString>
#include <QTextCodec>
#include <QCoreApplication>
#include <QFile>
#include <QProcess>
#include <QTimer>
#include <QNetworkReply>

#include "DapAbstractCommand.h"
#include "node_globals/NodeGlobals.h"

class DapVersionController : public DapAbstractCommand
{
public:

    static const QString LAST_VERSION;
    static const QString HAS_UPDATE;
    static const QString MESSAGE;
    static const QString URL;

    explicit DapVersionController(const QString &asServicename, QObject *parent = nullptr, const QString &cliPath = QString());
    ~DapVersionController();
public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    QNetworkAccessManager *s_netManager = nullptr;

    bool s_flagWait;
    bool s_hasUpdate;
    QString s_error;
    QString s_urlPath;
    QString s_suffix;
    QString s_downloadFilePath;
    QVariant s_lastVersion;
    QString s_numberVersion;
#ifdef Q_OS_WIN
    QFile* s_downloadfile = nullptr;
#endif
private:
    void checkUpdate();
    bool compareVersion();
    void createInstallScript();
    bool installPack();

private slots:
#ifdef Q_OS_WIN
    void downloadPack();
#endif

    void rcvReplyManager(QNetworkReply *reply);

};

#endif // DAPVERSIONCONTROLLER_H
