#include "DapNetGoRequest.h"

DapNetGoRequest::DapNetGoRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapNetGoRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    QString netActiveType = a_params.value(Dap::KeysParam::NETWORK_ACTIVE_TYPE).toString();

    if(network.isEmpty())return getError(QString("The network name is not specified"));
    if(nodeUrl.isEmpty())return getError(QString("The node url is not specified."));
    if(netActiveType.isEmpty())return getError(QString("The netActiveType is not specified."));

    auto command = QString("net -net %1 go %2")
                       .arg(network, netActiveType);


    return requestToNodeJSON(command, nodeUrl);
}
