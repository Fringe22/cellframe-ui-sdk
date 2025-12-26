#include "DapSrvDexMigrateRequest.h"

DapSrvDexMigrateRequest::DapSrvDexMigrateRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapSrvDexMigrateRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString wallet = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString from = a_params.value(Dap::KeysParam::FROM).toString();
    QString rate = a_params.value(Dap::KeysParam::RATE).toString();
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
    if (from.isEmpty())
    {
        return getError(QString("The from tx is not specified"));
    }
    if (rate.isEmpty())
    {
        return getError(QString("The rate is not specified"));
    }
    if (fee.isEmpty())
    {
        return getError(QString("The fee is not specified"));
    }
    if (nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified"));
    }

    // srv_dex migrate -net <net_name> -from <tx[:idx]> -rate <RATE> -fee <FEE> -w <wallet>
    QString command = QString("srv_dex migrate -net %1 -from %2 -rate %3 -fee %4 -w %5")
        .arg(network, from, rate, fee, wallet);

    return requestToNodeJSON(command, nodeUrl);
}

