#include "DapSrvDexPurchaseMultiRequest.h"

DapSrvDexPurchaseMultiRequest::DapSrvDexPurchaseMultiRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapSrvDexPurchaseMultiRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString wallet = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString orders = a_params.value(Dap::KeysParam::ORDERS).toString();
    QString value = a_params.value(Dap::KeysParam::VALUE).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    
    // Optional parameters
    QString unit = a_params.value(Dap::KeysParam::UNIT).toString();
    bool createLeftover = a_params.value(Dap::KeysParam::LEFTOVER_ENABLED).toBool();
    QString leftoverRate = a_params.value(Dap::KeysParam::LEFTOVER_RATE).toString();

    if (network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    if (wallet.isEmpty())
    {
        return getError(QString("The wallet name is not specified"));
    }
    if (orders.isEmpty())
    {
        return getError(QString("The orders list is not specified"));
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

    // srv_dex purchase_multi -net <net_name> -orders <hash1,hash2,...> -w <wallet> -value <value> [-unit sell|buy] -fee <fee> [-create_leftover_order] [-leftover_rate <rate>]
    QString command = QString("srv_dex purchase_multi -net %1 -orders %2 -w %3 -value %4 -fee %5")
        .arg(network, orders, wallet, value, fee);

    if (!unit.isEmpty())
    {
        command += QString(" -unit %1").arg(unit);
    }
    if (createLeftover)
    {
        command += " -create_leftover_order";
    }
    if (!leftoverRate.isEmpty())
    {
        command += QString(" -leftover_rate %1").arg(leftoverRate);
    }

    return requestToNodeJSON(command, nodeUrl);
}

