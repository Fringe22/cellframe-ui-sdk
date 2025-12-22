#include "DapMempoolListRequest.h"

DapMempoolListRequest::DapMempoolListRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapMempoolListRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString chain = a_params.value(Dap::KeysParam::CHAIN).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    QString address = a_params.value(Dap::KeysParam::ADDR).toString();
    QString walletAddr = a_params.value(Dap::KeysParam::WALLET_ADDRESS).toString();

    if(nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified."));
    }

    if(network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    auto command = QString("mempool list -net %1").arg(network);

    if(!address.isEmpty() || !walletAddr.isEmpty())
    {
        if(!walletAddr.isEmpty() && address.isEmpty())
        {
            address = walletAddr;
        }

        command += QString(" -addr %1").arg(address);
    }

    if(!chain.isEmpty())
        command += QString(" -chain %1").arg(chain);

    qDebug() << "[DapMempoolListRequest] Executing command:" << command;
    qDebug() << "[DapMempoolListRequest] Network:" << network << "Chain:" << chain << "Address:" << address << "WalletAddr:" << walletAddr;
    
    return requestToNodeJSON(command, nodeUrl);
}
