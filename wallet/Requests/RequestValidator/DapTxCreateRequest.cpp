#include "DapTxCreateRequest.h"

DapTxCreateRequest::DapTxCreateRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapTxCreateRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    QString wallet_name = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString address = a_params.value(Dap::KeysParam::ADDR).toString();
    QString token = a_params.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString value = a_params.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString lock_before = a_params.value("lock_before").toString();

    auto command = QString("tx_create -net %1 -from_wallet %2 -to_addr %3 -token %4 -value %5 -fee %6 ")
                       .arg(net, wallet_name, address, token, value, fee);

    // Add lock_before parameter if provided
    if(!lock_before.isEmpty())
    {
        command += QString(" -lock_before %1").arg(lock_before);
    }

    return requestToNodeJSON(command, nodeUrl);
}
