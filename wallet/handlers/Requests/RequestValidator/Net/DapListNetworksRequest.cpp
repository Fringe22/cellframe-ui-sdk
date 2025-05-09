#include "DapListNetworksRequest.h"

DapListNetworksRequest::DapListNetworksRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapListNetworksRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();

    if(nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified."));
    }

    auto command = QString("net list");

    return requestToNodeJSON(command, nodeUrl);
}
