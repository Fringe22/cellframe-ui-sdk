#include "DapSrvDexMarketRateRequest.h"

DapSrvDexMarketRateRequest::DapSrvDexMarketRateRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSrvDexMarketRateRequest::DapSrvDexMarketRateRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSrvDexMarketRateRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = a_params.value(Dap::KeysParam::PAIR).toString();
    QString from = a_params.value(Dap::KeysParam::FROM).toString();
    QString to = a_params.value(Dap::KeysParam::TO).toString();
    QString bucket = a_params.value(Dap::KeysParam::BUCKET).toString();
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

    // srv_dex market_rate -net <net_name> -pair <BASE/QUOTE> [-from <T0>] [-to <T1>] [-bucket <sec>]
    QString command = QString("srv_dex market_rate -net %1 -pair %2").arg(network, pair);
    
    if (!from.isEmpty())
    {
        command += QString(" -from %1").arg(from);
    }
    if (!to.isEmpty())
    {
        command += QString(" -to %1").arg(to);
    }
    if (!bucket.isEmpty())
    {
        command += QString(" -bucket %1").arg(bucket);
    }

    return requestToNodeJSON(command, nodeUrl);
}













