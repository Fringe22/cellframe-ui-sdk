#include "DapSrvDexOrderRemoveRequest.h"

DapSrvDexOrderRemoveRequest::DapSrvDexOrderRemoveRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapSrvDexOrderRemoveRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString wallet = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString orderHash = a_params.value(Dap::KeysParam::ORDER_HASH).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();

    if (network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    if (wallet.isEmpty())
    {
        return getError(QString("The wallet name is not specified"));
    }
    if (orderHash.isEmpty())
    {
        return getError(QString("The order hash is not specified"));
    }
    if (fee.isEmpty())
    {
        return getError(QString("The fee is not specified"));
    }
    if (nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified"));
    }

    // srv_dex order remove -net <net_name> -order <order_hash> -w <wallet> -fee <fee>
    QString command = QString("srv_dex order remove -net %1 -order %2 -w %3 -fee %4")
        .arg(network, orderHash, wallet, fee);

    return requestToNodeJSON(command, nodeUrl);
}

