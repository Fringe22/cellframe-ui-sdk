#include "DapRunToolCmdRequest.h"
#include "CellframeNode.h"

DapRunToolCmdRequest::DapRunToolCmdRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapRunToolCmdRequest::DapRunToolCmdRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapRunToolCmdRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    QString command = a_params.value(Dap::KeysParam::COMMAND_KEY).toString();
    if(command.isEmpty()) return getError(QString("The command is not specified."));

    return QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->toolCommand(command.toStdString()));
}
