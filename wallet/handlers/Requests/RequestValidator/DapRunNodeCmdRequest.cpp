#include "DapRunNodeCmdRequest.h"
#include "CellframeNode.h"

DapRunNodeCmdRequest::DapRunNodeCmdRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapRunNodeCmdRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    QString command = a_params.value(Dap::KeysParam::COMMAND_KEY).toString();
    if(command.isEmpty()) return getError(QString("The command is not specified."));

    return QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->nodeCommand(command.toStdString(), true));
}
