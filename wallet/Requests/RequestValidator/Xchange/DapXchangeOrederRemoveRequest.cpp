#include "DapXchangeOrederRemoveRequest.h"

DapXchangeOrederRemoveRequest::DapXchangeOrederRemoveRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapXchangeOrederRemoveRequest::DapXchangeOrederRemoveRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapXchangeOrederRemoveRequest::requestToNode(const QVariantMap& a_params)
{
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString hash = a_params.value(Dap::KeysParam::TX_HASH).toString();
    QString waletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("srv_xchange order remove -net %1 -order %2 -w %3 -fee %4")
                       .arg(net, hash, waletName, fee);

    return requestToNodeJSON(command, nodeUrl);
}
