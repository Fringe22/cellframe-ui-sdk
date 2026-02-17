#include "DapSrvStakeRewardRequest.h"

DapSrvStakeRewardRequest::DapSrvStakeRewardRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSrvStakeRewardRequest::DapSrvStakeRewardRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSrvStakeRewardRequest::requestToNode(const QVariantMap& a_params)
{
    auto net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if (net.isEmpty()) return getError(QString("The net is not specified."));

    QString nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    QString nodeAddr = a_params.value(Dap::KeysParam::ADDR).toString();
    if (nodeAddr.isEmpty()) return getError(QString("The node addr is not specified."));

    QString command = QString("srv_stake reward -net %1 -node_addr %2 -brief")
                         .arg(net, nodeAddr);

    return requestToNodeJSON(command, nodeUrl);
} 