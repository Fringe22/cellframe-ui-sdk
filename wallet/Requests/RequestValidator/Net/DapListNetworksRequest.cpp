#include "DapListNetworksRequest.h"

DapListNetworksRequest::DapListNetworksRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapListNetworksRequest::DapListNetworksRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapListNetworksRequest::requestToNode(const QVariantMap& a_params)
{
    // Get nodeUrl from context (priority) or params (fallback)
    QString url = getNodeUrl(a_params);

    if (url.isEmpty()) {
        return getError(QString("The node url is not specified."));
    }

    auto command = QString("net list");

    return requestToNodeJSON(command, url);
}
