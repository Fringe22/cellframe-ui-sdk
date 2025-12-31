#include "DapNodeListRequest.h"

DapNodeListRequest::DapNodeListRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapNodeListRequest::DapNodeListRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapNodeListRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = getNodeUrl(a_params);

    if(network.isEmpty()) return getError(QString("The network name is not specified"));
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("node list -net %1").arg(network);

    return requestToNodeJSON(command, nodeUrl);
}
