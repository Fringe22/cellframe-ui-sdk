#include "DapRunNodeCmdRequest.h"
#include "CellframeNode.h"

DapRunNodeCmdRequest::DapRunNodeCmdRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapRunNodeCmdRequest::DapRunNodeCmdRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapRunNodeCmdRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    QString command = a_params.value(Dap::KeysParam::COMMAND_KEY).toString();
    if(command.isEmpty()) return getError(QString("The command is not specified."));

    return QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->nodeCommand(command.toStdString(), true));
}
