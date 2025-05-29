#include "DapRunToolCmdRequest.h"
#include "CellframeNode.h"

DapRunToolCmdRequest::DapRunToolCmdRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapRunToolCmdRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    QString command = a_params.value(Dap::KeysParam::COMMAND_KEY).toString();
    if(command.isEmpty()) return getError(QString("The command is not specified."));

    return QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->toolCommand(command.toStdString()));
}
