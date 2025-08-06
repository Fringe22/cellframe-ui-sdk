#include "DapBlockListSignedInfoRequest.h"
#include "Helpers/CommandKeys.h"

DapBlockListSignedInfoRequest::DapBlockListSignedInfoRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapBlockListSignedInfoRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty()) return getError(QString("The network is not specified."));

    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    QString pKeyHash = a_params.value(Dap::KeysParam::PKEY_HASH).toString();
    if(pKeyHash.isEmpty()) return getError(QString("The pkey hash is not specified."));

    auto command = QString("block list signed -net %1 -chain main -pkey_hash %2")
                       .arg(network, pKeyHash);

    return requestToNodeJSON(command, nodeUrl);
} 