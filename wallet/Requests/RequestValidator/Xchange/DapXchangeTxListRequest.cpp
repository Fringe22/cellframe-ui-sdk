#include "DapXchangeTxListRequest.h"

DapXchangeTxListRequest::DapXchangeTxListRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapXchangeTxListRequest::DapXchangeTxListRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapXchangeTxListRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = getNodeUrl(a_params);

    if(network.isEmpty()) return getError(QString("The network name is not specified"));
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("srv_xchange tx_list -net %1")
                       .arg(network); // net

    if(QString address = a_params.value(Dap::KeysParam::WALLET_ADDRESS).toString(); !address.isEmpty())
        command += QString(" -addr %1 ")
                       .arg(address);

    return requestToNodeJSON(command, nodeUrl);
}
