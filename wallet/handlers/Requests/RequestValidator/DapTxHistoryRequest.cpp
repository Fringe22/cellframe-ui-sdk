#include "DapTxHistoryRequest.h"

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
        qWarning() << "[DapTxHistoryRequest] The node url is not specified.";
        return "";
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

    auto command = QString("tx_history -net %1 -addr %2").arg(network,address);

    return requestToNodeJSON(command, nodeUrl);
}
