#include "DapBlockCountInfoRequest.h"

DapBlockCountInfoRequest::DapBlockCountInfoRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapBlockCountInfoRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty()) return getError(QString("The network is not specified."));

    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("block count -net %1")
                       .arg(network);

    return requestToNodeJSON(command, nodeUrl);
} 