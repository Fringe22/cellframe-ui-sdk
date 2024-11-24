#include "DapRcvNotify.h"

DapRcvNotify::DapRcvNotify(const QString &asServicename, QObject *parent, const QString &asCliPath)
: DapAbstractCommand(asServicename, parent, asCliPath)
{

}

void DapRcvNotify::notifedFromService(const QVariant &args)
{
    emit clientNotifed(args);
}

/// Send a notification to the client. At the same time, you should not expect a response from the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
void DapRcvNotify::notifyToClient(const QVariant &args)
{

    QJsonDocument doc = QJsonDocument::fromVariant(args);

    DapRpcLocalServer * server = dynamic_cast<DapRpcLocalServer *>(m_parent);

    Q_ASSERT(server);

    DapRpcMessage request = DapRpcMessage::createNotification(QString("%1.%2").arg(this->getName()).arg("notifedFromService"), doc.toJson());
    server->notifyConnectedClients(request);
}
