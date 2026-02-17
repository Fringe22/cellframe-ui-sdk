#include "DapRemoveChainsRequest.h"

DapRemoveChainsRequest::DapRemoveChainsRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapRemoveChainsRequest::DapRemoveChainsRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapRemoveChainsRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = getNodeUrl(a_params);

    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    QString command("remove -chains");
    if(network.isEmpty())
    {
        command += " -all";
    }
    else
    {
        command += QString(" -net %1").arg(network);
    }
    return requestToNodeJSON(command, nodeUrl);
}
