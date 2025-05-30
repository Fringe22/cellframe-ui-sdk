#include "DapListTokensRequest.h"

DapListTokensRequest::DapListTokensRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapListTokensRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    QString command = QString("ledger list coins -net %1").arg(network);

    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();

    if(nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified."));
    }

    return requestToNodeJSON(command, nodeUrl);
}
