#include "DapSrvStakeDelegateRequest.h"

DapSrvStakeDelegateRequest::DapSrvStakeDelegateRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSrvStakeDelegateRequest::DapSrvStakeDelegateRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSrvStakeDelegateRequest::requestToNode(const QVariantMap& a_params)
{
    QString wallet_name = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString cert_name = a_params.value(Dap::KeysParam::CERT_NAME).toString();
    QString value = a_params.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();

    auto command = QString("srv_stake delegate -cert %1 -net %2 -w %3 -value %4 -fee %5")
                       .arg(cert_name, net, wallet_name, value, fee);

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    return requestToNodeJSON(command, nodeUrl);
}
