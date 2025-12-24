#include "DapExitRequest.h"

DapExitRequest::DapExitRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapExitRequest::DapExitRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapExitRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = getNodeUrl(a_params);

    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("exit");

    return requestToNodeJSON(command, nodeUrl);
}
