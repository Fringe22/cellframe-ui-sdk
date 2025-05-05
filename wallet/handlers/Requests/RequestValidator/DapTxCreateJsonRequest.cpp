#include "DapTxCreateJsonRequest.h"
#include "CellframeNode.h"

DapTxCreateJsonRequest::DapTxCreateJsonRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapTxCreateJsonRequest::requestToNode(const QVariantMap& a_params)
{
    // QString json = a_params.value(Dap::KeysParam::JSON).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    QString path    = a_params.value(Dap::KeysParam::PATH).toString();

    // if(json.isEmpty())return getError(QString("The json is not specified"));
    if(nodeUrl.isEmpty())return getError(QString("The node url is not specified."));

    auto command = QString("tx_create_json -json %1").arg(path);

    return requestToNodeJSON(command, nodeUrl);

    // QVariantMap mapReq;
    // mapReq.insert("method", "tx_create_json");
    // mapReq.insert("arguments", json);

    // auto result = QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->nodeCommand_MAP(mapReq));
    // return result.toUtf8();
}
