#include "DapSrvDexPurchaseAutoRequest.h"

DapSrvDexPurchaseAutoRequest::DapSrvDexPurchaseAutoRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapSrvDexPurchaseAutoRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString wallet = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString tokenSell = a_params.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString tokenBuy = a_params.value(Dap::KeysParam::TOKEN_BUY).toString();
    QString value = a_params.value(Dap::KeysParam::VALUE).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    
    // Optional parameters
    QString unit = a_params.value(Dap::KeysParam::UNIT).toString();
    QString minRate = a_params.value(Dap::KeysParam::MIN_RATE).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();
    bool createLeftover = a_params.value(Dap::KeysParam::LEFTOVER_ENABLED).toBool();
    QString leftoverRate = a_params.value(Dap::KeysParam::LEFTOVER_RATE).toString();
    bool dryRun = a_params.value("DRY_RUN").toBool();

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
    if (nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified"));
    }

    // srv_dex purchase_auto -net <net_name> -token_sell <ticker> -token_buy <ticker> -w <wallet> -value <value>
    // [-unit sell|buy] [-min_rate <r>] [-fee <value>] [-create_leftover_order] [-leftover_rate <rate>] [-dry-run]
    QString command = QString("srv_dex purchase_auto -net %1 -token_sell %2 -token_buy %3 -w %4 -value %5")
        .arg(network, tokenSell, tokenBuy, wallet, value);

    if (!unit.isEmpty())
    {
        command += QString(" -unit %1").arg(unit);
    }
    if (!minRate.isEmpty())
    {
        command += QString(" -min_rate %1").arg(minRate);
    }
    if (!fee.isEmpty())
    {
        command += QString(" -fee %1").arg(fee);
    }
    if (createLeftover)
    {
        command += " -create_leftover_order";
    }
    if (!leftoverRate.isEmpty())
    {
        command += QString(" -leftover_rate %1").arg(leftoverRate);
    }
    if (dryRun)
    {
        command += " -dry-run";
    }

    return requestToNodeJSON(command, nodeUrl);
}

