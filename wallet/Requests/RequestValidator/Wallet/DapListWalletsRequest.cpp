#include "DapListWalletsRequest.h"

DapListWalletsRequest::DapListWalletsRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapListWalletsRequest::DapListWalletsRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapListWalletsRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified."));
    }
    
    QString command = QString("wallet list");

    return requestToNodeJSON(command, nodeUrl);
}
