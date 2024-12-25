#include "DapQueueWalletInfoCommand.h"

DapQueueWalletInfoCommand::DapQueueWalletInfoCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapQueueWalletInfoCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    return m_queueData;
}

void DapQueueWalletInfoCommand::queueDataUpdate(const QVariant &data)
{
    m_queueData = data;
    emit queuedUpdated(m_queueData);
}

void DapQueueWalletInfoCommand::notifedFromService(const QVariant &args)
{
    emit clientNotifed(args);
}

void DapQueueWalletInfoCommand::notifyToClient(const QVariant &rcvData)
{
    QJsonDocument doc = QJsonDocument::fromJson(rcvData.toByteArray());

    DapRpcLocalServer * server = dynamic_cast<DapRpcLocalServer *>(m_parent);

    Q_ASSERT(server);

    DapRpcMessage request = DapRpcMessage::createNotification(QString("%1.%2").arg(this->getName()).arg("notifedFromService"), doc.toJson());
    server->notifyConnectedClients(request);
}
