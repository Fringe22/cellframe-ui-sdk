#include "DapExitRequest.h"

DapExitRequest::DapExitRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapExitRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();

    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("exit");

    return requestToNodeJSON(command, nodeUrl);
}
