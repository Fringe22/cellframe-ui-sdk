#include "DapSrvDexHistoryRequest.h"

DapSrvDexHistoryRequest::DapSrvDexHistoryRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSrvDexHistoryRequest::DapSrvDexHistoryRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSrvDexHistoryRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = a_params.value(Dap::KeysParam::PAIR).toString();
    QString orderHash = a_params.value(Dap::KeysParam::ORDER_HASH).toString();
    QString from = a_params.value(Dap::KeysParam::FROM).toString();
    QString to = a_params.value(Dap::KeysParam::TO).toString();
    QString bucket = a_params.value(Dap::KeysParam::BUCKET).toString();
    QString seller = a_params.value(Dap::KeysParam::SELLER).toString();
    QString buyer = a_params.value(Dap::KeysParam::BUYER).toString();
    QString nodeUrl = getNodeUrl(a_params);
    QString view = a_params.value(Dap::KeysParam::VIEW).toString();
    QString type = a_params.value(Dap::KeysParam::TYPE).toString();
    QString limit = a_params.value(Dap::KeysParam::LIMIT).toString();
    QString offset = a_params.value(Dap::KeysParam::OFFSET).toString();

    if (network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    if (pair.isEmpty() && orderHash.isEmpty())
    {
        return getError(QString("Either pair or order hash must be specified"));
    }
    if (nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified"));
    }

    // srv_dex history -net <net_name> [-pair <BASE/QUOTE> | -order <hash>] [-view events|ohlc|volume] [-type ...] [-from <ts>] [-to <ts>] [-seller <addr>] [-buyer <addr>]
    QString command = QString("srv_dex history -net %1").arg(network);
    
    if (!orderHash.isEmpty())
    {
        command += QString(" -order %1").arg(orderHash);
    }
    else if (!pair.isEmpty())
    {
        command += QString(" -pair %1").arg(pair);
    }
    
    if (!view.isEmpty())
    {
        command += QString(" -view %1").arg(view);
    }
    if (!type.isEmpty())
    {
        command += QString(" -type %1").arg(type);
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
    if (!limit.isEmpty())
    {
        command += QString(" -limit %1").arg(limit);
    }
    if (!offset.isEmpty())
    {
        command += QString(" -offset %1").arg(offset);
    }

    return requestToNodeJSON(command, nodeUrl);
}













