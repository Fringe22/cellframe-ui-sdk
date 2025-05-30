#include "DapSrvStakeInvalidateRequest.h"

DapSrvStakeInvalidateRequest::DapSrvStakeInvalidateRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapSrvStakeInvalidateRequest::requestToNode(const QVariantMap& a_params)
{
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString hash = a_params.value(Dap::KeysParam::TX_HASH).toString();
    QString waletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();

    auto command = QString("srv_stake invalidate -net %1 -tx %2 -w %3 -fee %4")
                       .arg(net, hash, waletName, fee);

    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    return requestToNodeJSON(command, nodeUrl);
}
