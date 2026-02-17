#include "DapSrvDexOrderBookRequest.h"

DapSrvDexOrderBookRequest::DapSrvDexOrderBookRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSrvDexOrderBookRequest::DapSrvDexOrderBookRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSrvDexOrderBookRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = a_params.value(Dap::KeysParam::PAIR).toString();
    int depth = a_params.value(Dap::KeysParam::DEPTH, 10).toInt();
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

    // srv_dex orderbook -net <net_name> -pair <BASE/QUOTE> -depth <N>
    QString command = QString("srv_dex orderbook -net %1 -pair %2 -depth %3")
                          .arg(network, pair, QString::number(depth));

    return requestToNodeJSON(command, nodeUrl);
}













