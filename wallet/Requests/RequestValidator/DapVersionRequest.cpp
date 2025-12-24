#include "DapVersionRequest.h"

DapVersionRequest::DapVersionRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapVersionRequest::DapVersionRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapVersionRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = getNodeUrl(a_params);

    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("version");

    return requestToNodeJSON(command, nodeUrl);
}
