#include "DapTxHistoryRequest.h"

DapTxHistoryRequest::DapTxHistoryRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapTxHistoryRequest::DapTxHistoryRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapTxHistoryRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString address = a_params.value(Dap::KeysParam::ADDR).toString();
    QString walletAddr = a_params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString nodeUrl = getNodeUrl(a_params);

    if(nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified."));
    }
    
    if(network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }

    if(!address.isEmpty() || !walletAddr.isEmpty())
    {
        if(!walletAddr.isEmpty() && address.isEmpty())
        {
            address = walletAddr;
        }
    }
    if(address.isEmpty())
    {
        return getError(QString("The address is not specified"));
    }

    auto command = QString("tx_history -net %1 -addr %2").arg(network, address);

    // Add pagination parameters if specified
    if(a_params.contains(Dap::KeysParam::LIMIT))
    {
        command += QString(" -limit %1").arg(a_params.value(Dap::KeysParam::LIMIT).toInt());
    }
    if(a_params.contains(Dap::KeysParam::OFFSET))
    {
        command += QString(" -offset %1").arg(a_params.value(Dap::KeysParam::OFFSET).toInt());
    }

    return requestToNodeJSON(command, nodeUrl);
}
