#include "DapSrvDexCancelAllBySellerRequest.h"

DapSrvDexCancelAllBySellerRequest::DapSrvDexCancelAllBySellerRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapSrvDexCancelAllBySellerRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString wallet = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString seller = a_params.value(Dap::KeysParam::SELLER).toString();
    QString pair = a_params.value(Dap::KeysParam::PAIR).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    
    // Optional parameters
    QString limit = a_params.value(Dap::KeysParam::LIMIT).toString();
    bool dryRun = a_params.value("DRY_RUN").toBool();

    if (network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    if (wallet.isEmpty())
    {
        return getError(QString("The wallet name is not specified"));
    }
    if (seller.isEmpty())
    {
        return getError(QString("The seller address is not specified"));
    }
    if (pair.isEmpty())
    {
        return getError(QString("The pair is not specified"));
    }
    if (fee.isEmpty())
    {
        return getError(QString("The fee is not specified"));
    }
    if (nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified"));
    }

    // srv_dex cancel_all_by_seller -net <net_name> -pair <BASE/QUOTE> -seller <addr> -w <wallet> -fee <fee> [-limit <N>] [-dry-run]
    QString command = QString("srv_dex cancel_all_by_seller -net %1 -pair %2 -seller %3 -w %4 -fee %5")
        .arg(network, pair, seller, wallet, fee);

    if (!limit.isEmpty())
    {
        command += QString(" -limit %1").arg(limit);
    }
    if (dryRun)
    {
        command += " -dry-run";
    }

    return requestToNodeJSON(command, nodeUrl);
}

