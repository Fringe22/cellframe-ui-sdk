#include "DapWalletInfoRequest.h"

DapWalletInfoRequest::DapWalletInfoRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapWalletInfoRequest::DapWalletInfoRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapWalletInfoRequest::requestToNode(const QVariantMap& a_params)
{
    QString command;
    if(a_params.value(Dap::KeysParam::WALLET_ADDRESS).toString().isEmpty())
    {
        QString walletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
        if(walletName.isEmpty()) return getError(QString("The wallet name is not specified"));
        QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
        if(network.isEmpty()) return getError(QString("The network name is not specified"));
        command = QString("wallet info -w %1 -net %2").arg(walletName, network);
    }
    else
    {
        QString walletAddr = a_params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
        if(walletAddr.isEmpty()) return getError(QString("The walletAddr is not specified"));
        command = QString("wallet info -addr %1").arg(walletAddr);
    }

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified."));
    }

    return requestToNodeJSON(command, nodeUrl);
}
