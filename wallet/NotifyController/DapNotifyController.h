#ifndef DAPNOTIFYCONTROLLER_H
#define DAPNOTIFYCONTROLLER_H

#include <QObject>
#include <QVariant>
#include <QDebug>
#include <QVariantMap>
#include <QIODevice>
#include <QLocalSocket>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTimer>

#include "CellframeNode.h"
#include "DataManager/NodeConfig.h"


class DapNotifyController : public QObject
{
    Q_OBJECT
public:
    explicit DapNotifyController(QObject *parent = nullptr);

    /**
     * @brief Initialize notify controller with node configuration
     * @param config Current node configuration (notify only works in LOCAL mode)
     */
    void init(const NodeConfig& config);

    Q_PROPERTY(bool isConnected READ isConnected NOTIFY notifySocketStateChanged)
    bool isConnected(){return m_isConnected;}

    void stateProcessing(QString status);
    bool getNotifySocketState(){return m_connectState;}
public slots:
    void tryConnectToNode();
private:
    QJsonDocument parseData(QString className, const QJsonObject obj, QString key, bool isArray);

signals:
    void notifySocketStateChanged(bool connectState);
    void netStates(QVariantMap netState);

    void sigNotifyRcvNetList(const QJsonDocument&);
    void sigNotifyRcvNetInfo(const QJsonDocument&);
    void sigNotifyRcvNetsInfo(const QJsonDocument&);
    void sigNotifyRcvWalletList(const QJsonDocument&);
    void sigNotifyRcvWalletInfo(const QJsonDocument&);
    void sigNotifyRcvWalletsInfo(const QJsonDocument&);

    void sigNotifyTimeOut();
public:
    void rcvData(QVariant);

private slots:
    void timeoutNetRcv();

private:
    QTimer *m_initTimer = nullptr;
    QTimer *m_timerCheckNetPack = nullptr;
    bool m_isConnected{false};
    bool m_connectState;
    std::shared_ptr<cellframe_node::notify::CellframeNotificationChannel> m_node_notify;
};

#endif // DAPNOTIFYCONTROLLER_H
