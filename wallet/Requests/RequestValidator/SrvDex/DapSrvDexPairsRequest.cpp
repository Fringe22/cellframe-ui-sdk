#include "DapSrvDexPairsRequest.h"

DapSrvDexPairsRequest::DapSrvDexPairsRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSrvDexPairsRequest::DapSrvDexPairsRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSrvDexPairsRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = getNodeUrl(a_params);

    if (network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    if (nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified"));
    }

    // srv_dex pairs -net <net_name>
    auto command = QString("srv_dex pairs -net %1").arg(network);

    return requestToNodeJSON(command, nodeUrl);
}













