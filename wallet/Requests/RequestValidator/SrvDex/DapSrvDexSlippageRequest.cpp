#include "DapSrvDexSlippageRequest.h"

DapSrvDexSlippageRequest::DapSrvDexSlippageRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSrvDexSlippageRequest::DapSrvDexSlippageRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSrvDexSlippageRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = a_params.value(Dap::KeysParam::PAIR).toString();
    QString value = a_params.value(Dap::KeysParam::VALUE).toString();
    QString side = a_params.value(Dap::KeysParam::SIDE).toString();
    QString unit = a_params.value(Dap::KeysParam::UNIT).toString();
    QString nodeUrl = getNodeUrl(a_params);

    if (network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    if (pair.isEmpty())
    {
        return getError(QString("The pair is not specified"));
    }
    if (value.isEmpty())
    {
        return getError(QString("The value is not specified"));
    }
    if (side.isEmpty())
    {
        return getError(QString("The side (buy|sell) is not specified"));
    }
    if (unit.isEmpty())
    {
        return getError(QString("The unit (base|quote) is not specified"));
    }
    if (nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified"));
    }

    // srv_dex slippage -net <net_name> -pair <BASE/QUOTE> -value <VALUE> -side buy|sell -unit base|quote
    QString command = QString("srv_dex slippage -net %1 -pair %2 -value %3 -side %4 -unit %5")
                          .arg(network, pair, value, side, unit);

    return requestToNodeJSON(command, nodeUrl);
}













