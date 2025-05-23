#include "DapPollListRequest.h"

DapPollListRequest::DapPollListRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapPollListRequest::requestToNode(const QVariantMap& a_params)
{
    auto net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(net.isEmpty())return getError(QString("The network is not specified."));
    auto command = QString("poll list -net %1").arg(net);

    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty())return getError(QString("The node url is not specified."));

    return requestToNodeJSON(command, nodeUrl);
}
