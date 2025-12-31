#include "DapMempoolCheckRequest.h"

DapMempoolCheckRequest::DapMempoolCheckRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapMempoolCheckRequest::DapMempoolCheckRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapMempoolCheckRequest::requestToNode(const QVariantMap& a_params)
{
    auto net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    auto hash = a_params.value(Dap::KeysParam::TX_HASH).toString();

    if(net.isEmpty() || hash.isEmpty())
    {
        return getError(QString("No argument."));
    }

    // Get nodeUrl from context (priority) or params (fallback)
    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) {
        return getError(QString("The node url is not specified."));
    }

    auto command = QString("mempool check -net %1 -datum %2")
                       .arg(net, hash);

    return requestToNodeJSON(command, nodeUrl);
}
