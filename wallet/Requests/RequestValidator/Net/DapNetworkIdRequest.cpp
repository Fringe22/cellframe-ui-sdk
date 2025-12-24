#include "DapNetworkIdRequest.h"

DapNetworkIdRequest::DapNetworkIdRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapNetworkIdRequest::DapNetworkIdRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapNetworkIdRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty()) return getError(QString("The network is not specified."));

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("net -net %1 get id").arg(network);

    return requestToNodeJSON(command, nodeUrl);
}
