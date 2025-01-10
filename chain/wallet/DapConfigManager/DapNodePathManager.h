#ifndef DAPNODEPATHMANAGER_H
#define DAPNODEPATHMANAGER_H

#include <QObject>
#include <QSharedMemory>
#include <QDataStream>
#include <QDebug>
#include <QBuffer>
#include <QFileInfo>
#include <QDir>
#include <QRegularExpression>
#include <QRegularExpressionMatch>

#include "DapNodeInstallManager.h"
#include "CellframeNode.h"
#include "node_globals/NodeGlobals.h"

#ifdef WIN32
#include <windows.h>
#endif

class DapNodePathManager: public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(DapNodePathManager)

    explicit DapNodePathManager(QObject *parent = nullptr);

public:
    static DapNodePathManager &getInstance();

    Q_PROPERTY(int nodeInstalled READ nodeInstalled NOTIFY nodeInstalledChanged)
    bool nodeInstalled();
    QString getTarget(){return m_target;}
    QString getUrlForNodeDownload();
    void checkNeedDownload();

    void init();


    DapNodeInstallManager *m_instMngr;


    QString getNodeUrl(const QString& ver = "");

    void tryCheckUrl(const QString& url);

public slots:
    void slotCheckUpdateNode(QString currentNodeVersion);
    void slotReinit();
    //    void slotBreakInstallNode();
signals:
    Q_INVOKABLE void signalIsNeedInstallNode(bool isNeed, QString url);

    void nodeInstalledChanged();
    void checkedUrlSignal(bool check);
    void signalReinitFinish();

private:
    QString m_keyName = "NodePathInit";
    QString m_target{""};
};

#endif // DAPNODEPATHMANAGER_H
