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

    // Base command: srv_dex order create -net <net_name> -token_sell <ticker> -token_buy <ticker> -w <wallet> -value <value> -rate <rate> -fee <fee>
    QString command = QString("srv_dex order create -net %1 -token_sell %2 -token_buy %3 -w %4 -value %5 -rate %6 -fee %7")
        .arg(network, tokenSell, tokenBuy, wallet, value, rate, fee);
    
    // Add fill policy parameters if specified
    // Format: [-fill_policy AON|min|min_from_origin] [-min_fill_pct <0-100>] [-min_fill_value <amount>]
    QString fillPolicy = a_params.value(Dap::KeysParam::FILL_POLICY).toString();
    QString minFillValue = a_params.value(Dap::KeysParam::MIN_FILL_VALUE).toString();
    
    if (!fillPolicy.isEmpty() && fillPolicy != "any")
    {
        if (fillPolicy == "aon")
        {
            command += " -fill_policy AON";
        }
        else if (fillPolicy == "min")
        {
            command += " -fill_policy min";
            if (!minFillValue.isEmpty())
            {
                command += QString(" -min_fill_value %1").arg(minFillValue);
            }
        }
        else if (fillPolicy == "min_percent")
        {
            command += " -fill_policy min";
            if (!minFillValue.isEmpty())
            {
                command += QString(" -min_fill_pct %1").arg(minFillValue);
            }
        }
        else if (fillPolicy == "min_from_origin")
        {
            command += " -fill_policy min_from_origin";
            if (!minFillValue.isEmpty())
            {
                command += QString(" -min_fill_pct %1").arg(minFillValue);
            }
        }
    }
    
    // Note: leftover functionality would be handled at a higher level 
    // (creating a separate counter-order after the main order is filled)
    // The leftover_enabled and leftover_rate parameters are stored but not
    // directly used in the CLI command - they're processed in the UI/module layer

    return requestToNodeJSON(command, nodeUrl);
}

