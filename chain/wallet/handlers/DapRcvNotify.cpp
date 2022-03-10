#include "DapRcvNotify.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapRcvNotify::DapRcvNotify(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

void DapRcvNotify::notifyToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                        const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                        const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                        const QVariant &arg10)
{
    QVariantList params;
    if (arg1.isValid()) params.append(arg1);
    if (arg2.isValid()) params.append(arg2);
    if (arg3.isValid()) params.append(arg3);
    if (arg4.isValid()) params.append(arg4);
    if (arg5.isValid()) params.append(arg5);
    if (arg6.isValid()) params.append(arg6);
    if (arg7.isValid()) params.append(arg7);
    if (arg8.isValid()) params.append(arg8);
    if (arg9.isValid()) params.append(arg9);
    if (arg10.isValid()) params.append(arg10);

    DapRpcLocalServer * server = dynamic_cast<DapRpcLocalServer *>(m_parent);

    Q_ASSERT(server);

    DapRpcMessage request = DapRpcMessage::createNotification(QString("%1.%2").arg(this->getName()).arg("notifedFromService"), QJsonArray::fromVariantList(params));
    server->notifyConnectedClients(request);
}

