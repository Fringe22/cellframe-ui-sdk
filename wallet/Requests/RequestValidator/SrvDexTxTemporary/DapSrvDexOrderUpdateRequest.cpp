#include "DapSrvDexOrderUpdateRequest.h"

DapSrvDexOrderUpdateRequest::DapSrvDexOrderUpdateRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapSrvDexOrderUpdateRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString wallet = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString orderHash = a_params.value(Dap::KeysParam::ORDER_HASH).toString();
    QString value = a_params.value(Dap::KeysParam::VALUE).toString();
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
    if (value.isEmpty())
    {
        return getError(QString("The value is not specified"));
    }
    if (fee.isEmpty())
    {
        return getError(QString("The fee is not specified"));
    }
    if (nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified"));
    }

    // srv_dex order update -net <net_name> -order <root_hash> -w <wallet> -value <value> -fee <fee>
    QString command = QString("srv_dex order update -net %1 -order %2 -w %3 -value %4 -fee %5")
        .arg(network, orderHash, wallet, value, fee);

    return requestToNodeJSON(command, nodeUrl);
}

