#include "DapSrvDexStatusRequest.h"

DapSrvDexStatusRequest::DapSrvDexStatusRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSrvDexStatusRequest::DapSrvDexStatusRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSrvDexStatusRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = a_params.value(Dap::KeysParam::PAIR).toString();
    QString seller = a_params.value(Dap::KeysParam::SELLER).toString();
    QString nodeUrl = getNodeUrl(a_params);

    if (network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    if (pair.isEmpty())
    {
        return getError(QString("The pair is not specified"));
    }
    if (nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified"));
    }

    // srv_dex status -net <net_name> -pair <BASE/QUOTE> [-seller <addr>]
    QString command = QString("srv_dex status -net %1 -pair %2").arg(network, pair);
    
    if (!seller.isEmpty())
    {
        command += QString(" -seller %1").arg(seller);
    }

    return requestToNodeJSON(command, nodeUrl);
}













