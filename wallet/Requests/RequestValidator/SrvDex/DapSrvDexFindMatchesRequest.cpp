#include "DapSrvDexFindMatchesRequest.h"

DapSrvDexFindMatchesRequest::DapSrvDexFindMatchesRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSrvDexFindMatchesRequest::DapSrvDexFindMatchesRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSrvDexFindMatchesRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString orderHash = a_params.value(Dap::KeysParam::ORDER_HASH).toString();
    QString walletAddress = a_params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString nodeUrl = getNodeUrl(a_params);

    if (network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    if (orderHash.isEmpty())
    {
        return getError(QString("The order hash is not specified"));
    }
    if (walletAddress.isEmpty())
    {
        return getError(QString("The wallet address is not specified"));
    }
    if (nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified"));
    }

    // srv_dex find_matches -net <net_name> -order <hash> -addr <wallet_addr>
    QString command = QString("srv_dex find_matches -net %1 -order %2 -addr %3")
        .arg(network, orderHash, walletAddress);

    return requestToNodeJSON(command, nodeUrl);
}


