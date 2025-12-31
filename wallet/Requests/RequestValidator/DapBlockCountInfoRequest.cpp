#include "DapBlockCountInfoRequest.h"

DapBlockCountInfoRequest::DapBlockCountInfoRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapBlockCountInfoRequest::DapBlockCountInfoRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapBlockCountInfoRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty()) return getError(QString("The network is not specified."));

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("block count -net %1")
                       .arg(network);

    return requestToNodeJSON(command, nodeUrl);
} 