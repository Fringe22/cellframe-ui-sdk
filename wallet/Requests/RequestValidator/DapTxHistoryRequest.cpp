#include "DapTxHistoryRequest.h"

#include <QDebug>

DapTxHistoryRequest::DapTxHistoryRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapTxHistoryRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString address = a_params.value(Dap::KeysParam::ADDR).toString();
    QString walletAddr = a_params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();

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

    if (a_params.contains(Dap::KeysParam::LIMIT))
    {
        int limit = a_params.value(Dap::KeysParam::LIMIT).toInt();
        if (limit > 0)
        {
            command += QString(" -limit %1").arg(limit);
        }
    }

    if (a_params.contains(Dap::KeysParam::OFFSET))
    {
        int offset = a_params.value(Dap::KeysParam::OFFSET).toInt();
        if (offset > 0)
        {
            command += QString(" -offset %1").arg(offset);
        }
    }

    return requestToNodeJSON(command, nodeUrl);
}
