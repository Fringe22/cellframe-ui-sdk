#include "DapNetListChainsRequest.h"

DapNetListChainsRequest::DapNetListChainsRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapNetListChainsRequest::DapNetListChainsRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapNetListChainsRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = getNodeUrl(a_params);

    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("net list chains");

    return requestToNodeJSON(command, nodeUrl);
}
