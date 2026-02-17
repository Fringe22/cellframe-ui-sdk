#include "DapSrvStakeOrderCreateValidatorRequest.h"

DapSrvStakeOrderCreateValidatorRequest::DapSrvStakeOrderCreateValidatorRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSrvStakeOrderCreateValidatorRequest::DapSrvStakeOrderCreateValidatorRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSrvStakeOrderCreateValidatorRequest::requestToNode(const QVariantMap& a_params)
{
    auto net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    auto valMin = a_params.value(Dap::KeysParam::VALUE_MIN).toString();
    auto valMax = a_params.value(Dap::KeysParam::VALUE_MIN).toString();
    auto tax = a_params.value(Dap::KeysParam::TAX).toString();
    auto certName = a_params.value(Dap::KeysParam::CERT_NAME).toString();

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("srv_stake order create validator -net %1 -value_min %2 -value_max %3 -tax %4 -cert %5")
                       .arg(net, valMin, valMax, tax, certName);

    return requestToNodeJSON(command, nodeUrl);
}
