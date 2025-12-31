#include "DapNodeDumpRequest.h"

DapNodeDumpRequest::DapNodeDumpRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapNodeDumpRequest::DapNodeDumpRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapNodeDumpRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = getNodeUrl(a_params);

    if(network.isEmpty()) return getError(QString("The network name is not specified"));
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("node dump -net %1").arg(network);

    return requestToNodeJSON(command, nodeUrl);
}
