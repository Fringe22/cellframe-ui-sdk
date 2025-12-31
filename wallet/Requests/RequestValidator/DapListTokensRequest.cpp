#include "DapListTokensRequest.h"

DapListTokensRequest::DapListTokensRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapListTokensRequest::DapListTokensRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapListTokensRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    QString command = QString("ledger list coins -net %1").arg(network);

    QString nodeUrl = getNodeUrl(a_params);

    if(nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified."));
    }

    return requestToNodeJSON(command, nodeUrl);
}
