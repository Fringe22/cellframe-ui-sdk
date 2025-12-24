#include "DapStakeLockHoldRequest.h"

DapStakeLockHoldRequest::DapStakeLockHoldRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapStakeLockHoldRequest::DapStakeLockHoldRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapStakeLockHoldRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));
    
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString token = a_params.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString waletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString timeStaking = a_params.value(Dap::KeysParam::TIME_STAKING).toString();
    QString value = a_params.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();
    QString reinvest = a_params.value(Dap::KeysParam::REINVEST).toString();

    QString command = QString("stake_lock hold -net %1 -w %2 -time_staking %3 -token %4 -value %5 -reinvest %6 -fee %7")
                        .arg(net, waletName, timeStaking, token, value, reinvest, fee);

    return requestToNodeJSON(command, nodeUrl);
}
