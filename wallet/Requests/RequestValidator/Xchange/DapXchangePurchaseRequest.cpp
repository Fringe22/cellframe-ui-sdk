#include "DapXchangePurchaseRequest.h"

DapXchangePurchaseRequest::DapXchangePurchaseRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapXchangePurchaseRequest::DapXchangePurchaseRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapXchangePurchaseRequest::requestToNode(const QVariantMap& a_params)
{
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString hash = a_params.value(Dap::KeysParam::TX_HASH).toString();
    QString waletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();
    QString amount = a_params.value(Dap::KeysParam::AMOUNT).toString();

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("srv_xchange purchase -order %1 -net %2 -w %3 -value %4 -fee %5")
                       .arg(hash, net, waletName, amount, fee);

    return requestToNodeJSON(command, nodeUrl);
}
