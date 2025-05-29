#include "DapRemoveGDBRequest.h"

DapRemoveGDBRequest::DapRemoveGDBRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapRemoveGDBRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty())return getError(QString("The node url is not specified."));

    QString command = QString("remove -gdb");

    return requestToNodeJSON(command, nodeUrl);
}
