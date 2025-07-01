#include "DapNodeDumpRequest.h"

DapNodeDumpRequest::DapNodeDumpRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapNodeDumpRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();

    if(network.isEmpty())return getError(QString("The network name is not specified"));
    if(nodeUrl.isEmpty())return getError(QString("The node url is not specified."));

    auto command = QString("node dump -net %1").arg(network);

    return requestToNodeJSON(command, nodeUrl);
}
