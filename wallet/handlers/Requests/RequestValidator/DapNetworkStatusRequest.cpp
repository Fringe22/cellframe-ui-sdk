#include "DapNetworkStatusRequest.h"

DapNetworkStatusRequest::DapNetworkStatusRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapNetworkStatusRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified."));
    }
    QString command = QString("net -net %1 get status").arg(network);
    return requestToNodeJSON(command, nodeUrl);
}
