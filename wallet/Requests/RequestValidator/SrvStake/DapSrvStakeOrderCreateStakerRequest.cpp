#include "DapSrvStakeOrderCreateStakerRequest.h"

DapSrvStakeOrderCreateStakerRequest::DapSrvStakeOrderCreateStakerRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSrvStakeOrderCreateStakerRequest::DapSrvStakeOrderCreateStakerRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSrvStakeOrderCreateStakerRequest::requestToNode(const QVariantMap& a_params)
{
    auto net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    auto fee = a_params.value(Dap::KeysParam::FEE).toString();
    auto walletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    auto value = a_params.value(Dap::KeysParam::AMOUNT).toString();
    auto tax = a_params.value(Dap::KeysParam::TAX).toString();

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("srv_stake order create staker -net %1 -w %2 -value %3 -fee %4 -tax %5")
                       .arg(net, walletName, value, fee, tax);
 
    if(a_params.contains(Dap::KeysParam::ADDR) && !a_params.value(Dap::KeysParam::ADDR).toString().isEmpty())
    {
        command.append(QString(" -addr %1").arg(a_params.value(Dap::KeysParam::ADDR).toString()));
    }

    return requestToNodeJSON(command, nodeUrl);
}
