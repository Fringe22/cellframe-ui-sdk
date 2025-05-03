#include "DapSrvStakeOrderCreateRequest.h"

DapSrvStakeOrderCreateRequest::DapSrvStakeOrderCreateRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapSrvStakeOrderCreateRequest::requestToNode(const QVariantMap& a_params)
{
    auto net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    auto fee = a_params.value(Dap::KeysParam::FEE).toString();
    auto cert = a_params.value(Dap::KeysParam::CERT_NAME).toString();

    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty())return getError(QString("The node url is not specified."));

    auto command = QString("srv_stake order create -net %1 -value %2 -cert %3")
                       .arg(net, fee, cert);

    return requestToNodeJSON(command, nodeUrl);
}
