#include "DapPollDumpRequest.h"

DapPollDumpRequest::DapPollDumpRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapPollDumpRequest::DapPollDumpRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapPollDumpRequest::requestToNode(const QVariantMap& a_params)
{
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString hash = a_params.value(Dap::KeysParam::TX_HASH).toString();
    if(hash.isEmpty() || net.isEmpty()) return getError(QString("No argument"));

    auto command = QString("poll dump -net %1 -hash %2").arg(net, hash);

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    return requestToNodeJSON(command, nodeUrl);
}
