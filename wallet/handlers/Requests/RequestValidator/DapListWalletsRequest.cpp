#include "DapListWalletsRequest.h"

DapListWalletsRequest::DapListWalletsRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapListWalletsRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified."));
    }
    
    QString command = QString("wallet list");

    return requestToNodeJSON(command, nodeUrl);
}
