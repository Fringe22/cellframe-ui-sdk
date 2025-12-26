#include "DapSrvDexOrderCreateRequest.h"

DapSrvDexOrderCreateRequest::DapSrvDexOrderCreateRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapSrvDexOrderCreateRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString wallet = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString tokenSell = a_params.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString tokenBuy = a_params.value(Dap::KeysParam::TOKEN_BUY).toString();
    QString value = a_params.value(Dap::KeysParam::VALUE).toString();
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
    if (tokenSell.isEmpty())
    {
        return getError(QString("The token_sell is not specified"));
    }
    if (tokenBuy.isEmpty())
    {
        return getError(QString("The token_buy is not specified"));
    }
    if (value.isEmpty())
    {
        return getError(QString("The value is not specified"));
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

    // srv_dex order create -net <net_name> -token_sell <ticker> -token_buy <ticker> -w <wallet> -value <value> -rate <rate> -fee <fee>
    QString command = QString("srv_dex order create -net %1 -token_sell %2 -token_buy %3 -w %4 -value %5 -rate %6 -fee %7")
        .arg(network, tokenSell, tokenBuy, wallet, value, rate, fee);

    return requestToNodeJSON(command, nodeUrl);
}

