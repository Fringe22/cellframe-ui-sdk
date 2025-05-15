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
#include <QtConcurrent/QtConcurrent>
#include <QEventLoop>

#include "DapAbstractCommand.h"
#include "node_globals/NodeGlobals.h"

class DapVersionController : public DapAbstractCommand
{
public:

    static const QString LAST_VERSION;
    static const QString HAS_UPDATE;
    static const QString MESSAGE;
    static const QString URL;

    using Callback = std::function<void(const QString &)>;
    void checkUpdateAsync(Callback callback);

    explicit DapVersionController(const QString &asServicename, QObject *parent = nullptr, const QString &cliPath = QString());
    ~DapVersionController();
public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    bool s_hasUpdate;
    QString m_urlPath;
    QString m_downloadFilePath;
    QString m_lastVersion;
    QString m_numberVersion;
#ifdef Q_OS_WIN
    QFile* s_downloadfile = nullptr;
#endif
private:
    QString checkUpdate();
    bool compareVersion();
    void createInstallScript();
    bool installPack();

private slots:
#ifdef Q_OS_WIN
    void downloadPack();
#endif
};

#endif // DAPVERSIONCONTROLLER_H
