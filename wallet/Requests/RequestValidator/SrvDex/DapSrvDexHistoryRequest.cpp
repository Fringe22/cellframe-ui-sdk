#include "DapSrvDexHistoryRequest.h"

DapSrvDexHistoryRequest::DapSrvDexHistoryRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapSrvDexHistoryRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = a_params.value(Dap::KeysParam::PAIR).toString();
    QString from = a_params.value(Dap::KeysParam::FROM).toString();
    QString to = a_params.value(Dap::KeysParam::TO).toString();
    QString bucket = a_params.value(Dap::KeysParam::BUCKET).toString();
    QString seller = a_params.value(Dap::KeysParam::SELLER).toString();
    QString buyer = a_params.value(Dap::KeysParam::BUYER).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    QString mode = a_params.value(Dap::KeysParam::MODE).toString();
    bool includeOrders = a_params.value(Dap::KeysParam::INCLUDE_ORDERS).toBool();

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

    // srv_dex history -net <net_name> -pair <BASE/QUOTE> [-mode trades] [-from <T0>] [-to <T1>] [-bucket <sec>] [-seller <addr>]
    QString command = QString("srv_dex history -net %1 -pair %2").arg(network, pair);
    
    if (!mode.isEmpty())
    {
        command += QString(" -mode %1").arg(mode);
    }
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
    if (!seller.isEmpty())
    {
        command += QString(" -seller %1").arg(seller);
    }
    if (!buyer.isEmpty())
    {
        command += QString(" -buyer %1").arg(buyer);
    }
    if (includeOrders)
    {
        command += " -orders";
    }

    return requestToNodeJSON(command, nodeUrl);
}













