#include "DapRemoveGDBRequest.h"

DapRemoveGDBRequest::DapRemoveGDBRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapRemoveGDBRequest::DapRemoveGDBRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapRemoveGDBRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    QString command = QString("remove -gdb");

    return requestToNodeJSON(command, nodeUrl);
}
