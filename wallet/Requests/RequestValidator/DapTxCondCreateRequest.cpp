#include "DapTxCondCreateRequest.h"

DapTxCondCreateRequest::DapTxCondCreateRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapTxCondCreateRequest::DapTxCondCreateRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapTxCondCreateRequest::requestToNode(const QVariantMap& a_params)
{
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString token = a_params.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString waletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString cert = a_params.value(Dap::KeysParam::CERT_NAME).toString();
    QString pkeyHash = a_params.value(Dap::KeysParam::PKEY_HASH).toString();
    QString value = a_params.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();
    QString unit = a_params.value(Dap::KeysParam::UNIT).toString();
    QString srv_uid = a_params.value(Dap::KeysParam::SRV_UID).toString();

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    QString command;
    if (!pkeyHash.isEmpty()) {
        command = QString("tx_cond_create -net %1 -token %2 -w %3 -pkey %4 -value %5 -fee %6 -unit %7 -srv_uid %8")
                       .arg(net, token, waletName, pkeyHash, value, fee, unit, srv_uid);
    } else {
        command = QString("tx_cond_create -net %1 -token %2 -w %3 -cert %4 -value %5 -fee %6 -unit %7 -srv_uid %8")
                       .arg(net, token, waletName, cert, value, fee, unit, srv_uid);
    }

    return requestToNodeJSON(command, nodeUrl);
}
