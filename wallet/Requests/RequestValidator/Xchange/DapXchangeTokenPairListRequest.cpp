#include "DapXchangeTokenPairListRequest.h"

DapXchangeTokenPairListRequest::DapXchangeTokenPairListRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapXchangeTokenPairListRequest::DapXchangeTokenPairListRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapXchangeTokenPairListRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = getNodeUrl(a_params);

    if(network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    if(nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified."));
    }

    auto command = QString("srv_xchange token_pair -net %1 list all").arg(network);

    return requestToNodeJSON(command, nodeUrl);
}
