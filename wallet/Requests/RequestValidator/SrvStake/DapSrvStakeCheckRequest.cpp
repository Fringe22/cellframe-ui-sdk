#include "DapSrvStakeCheckRequest.h"

DapSrvStakeCheckRequest::DapSrvStakeCheckRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapSrvStakeCheckRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString txHash = a_params.value(Dap::KeysParam::TX_HASH).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();

    if(nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified."));
    }
    
    if(network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }

    if(txHash.isEmpty())
    {
        return getError(QString("The transaction hash is not specified"));
    }

    auto command = QString("srv_stake check -net %1 -tx %2").arg(network, txHash);

    return requestToNodeJSON(command, nodeUrl);
} 