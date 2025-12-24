#include "DapStakeLockTakeRequest.h"

DapStakeLockTakeRequest::DapStakeLockTakeRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapStakeLockTakeRequest::DapStakeLockTakeRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapStakeLockTakeRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));
    
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString hash = a_params.value(Dap::KeysParam::TX_HASH).toString();
    QString waletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();

    QString command = QString("stake_lock take -net %1 -w %2 -tx %3 -fee %4")
                        .arg(net, waletName, hash, fee);

    return requestToNodeJSON(command, nodeUrl);
}
