#include "DapSrvDexTvlRequest.h"

DapSrvDexTvlRequest::DapSrvDexTvlRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapSrvDexTvlRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString token = a_params.value(Dap::KeysParam::TOKEN).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();

    if (network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    if (token.isEmpty())
    {
        return getError(QString("The token is not specified"));
    }
    if (nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified"));
    }

    // srv_dex tvl -net <net_name> -token <ticker>
    QString command = QString("srv_dex tvl -net %1 -token %2").arg(network, token);

    return requestToNodeJSON(command, nodeUrl);
}













