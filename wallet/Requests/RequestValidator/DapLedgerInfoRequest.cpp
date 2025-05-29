#include "DapLedgerInfoRequest.h"

DapLedgerInfoRequest::DapLedgerInfoRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapLedgerInfoRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty()) return getError(QString("The network is not specified."));

    QString hash = a_params.value(Dap::KeysParam::TX_HASH).toString();
    if(hash.isEmpty()) return getError(QString("The tx_hash is not specified."));

    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("ledger info -hash %1 -net %2")
                       .arg(hash, network);

    return requestToNodeJSON(command, nodeUrl);
}
