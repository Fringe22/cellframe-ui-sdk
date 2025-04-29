#include "DapFeeRequest.h"

DapFeeRequest::DapFeeRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapFeeRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();

    if(network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    if(nodeUrl.isEmpty())
    {
        qWarning() << "[DapFeeRequest] The node url is not specified.";
        return "";
    }

    auto command = QString("net -net %1 get fee").arg(network);

    return requestToNodeJSON(command, nodeUrl);
}
