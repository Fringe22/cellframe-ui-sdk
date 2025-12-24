#include "DapNodeDelRequest.h"

DapNodeDelRequest::DapNodeDelRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapNodeDelRequest::DapNodeDelRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapNodeDelRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = getNodeUrl(a_params);
    QString address = a_params.value(Dap::KeysParam::ADDR).toString();

    if(network.isEmpty()) return getError(QString("The network name is not specified"));
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));
    if(address.isEmpty()) return getError(QString("The address is not specified."));

    auto command = QString("node del -net %1 -addr %2").arg(network, address);

    return requestToNodeJSON(command, nodeUrl);
}
