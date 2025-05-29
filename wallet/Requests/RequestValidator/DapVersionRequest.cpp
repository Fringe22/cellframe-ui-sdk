#include "DapVersionRequest.h"

DapVersionRequest::DapVersionRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapVersionRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();

    if(nodeUrl.isEmpty())return getError(QString("The node url is not specified."));

    auto command = QString("version");

    return requestToNodeJSON(command, nodeUrl);
}
