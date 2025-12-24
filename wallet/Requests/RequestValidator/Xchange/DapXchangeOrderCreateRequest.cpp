#include "DapXchangeOrderCreateRequest.h"

DapXchangeOrderCreateRequest::DapXchangeOrderCreateRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapXchangeOrderCreateRequest::DapXchangeOrderCreateRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapXchangeOrderCreateRequest::requestToNode(const QVariantMap& a_params)
{
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString token_sell = a_params.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString token_buy = a_params.value(Dap::KeysParam::TOKEN_BUY).toString();
    QString waletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString amount = a_params.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();
    QString rate = a_params.value(Dap::KeysParam::RATE).toString();

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("srv_xchange order create -net %1 -token_sell %2 -token_buy %3 -w %4 -value %5 -rate %6 -fee %7")
                       .arg(net, token_sell, token_buy, waletName, amount, rate, fee);

    return requestToNodeJSON(command, nodeUrl);
}
