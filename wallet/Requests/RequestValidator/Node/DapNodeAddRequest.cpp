#include "DapNodeAddRequest.h"

DapNodeAddRequest::DapNodeAddRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapNodeAddRequest::DapNodeAddRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapNodeAddRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = getNodeUrl(a_params);

    if(network.isEmpty()) return getError(QString("The network name is not specified"));
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("node add -net %1").arg(network);

    if(a_params.contains(Dap::KeysParam::PORT))
    {
        command += QString(" -port %1").arg(a_params.value(Dap::KeysParam::PORT).toString());// port
    }

    return requestToNodeJSON(command, nodeUrl);
}
