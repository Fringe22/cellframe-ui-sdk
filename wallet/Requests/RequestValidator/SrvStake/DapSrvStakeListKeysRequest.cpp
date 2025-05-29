#include "DapSrvStakeListKeysRequest.h"

DapSrvStakeListKeysRequest::DapSrvStakeListKeysRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapSrvStakeListKeysRequest::requestToNode(const QVariantMap& a_params)
{
    auto net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(net.isEmpty())return getError(QString("The net is not specified."));

    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty())return getError(QString("The node url is not specified."));

    QString command = QString("srv_stake list keys -net %1").arg(net);

    return requestToNodeJSON(command, nodeUrl);
}
