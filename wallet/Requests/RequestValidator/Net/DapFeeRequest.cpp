#include "DapFeeRequest.h"

DapFeeRequest::DapFeeRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapFeeRequest::DapFeeRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapFeeRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = getNodeUrl(a_params);

    if(network.isEmpty()) return getError(QString("The network name is not specified"));
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("net -net %1 get fee").arg(network);

    return requestToNodeJSON(command, nodeUrl);
}
