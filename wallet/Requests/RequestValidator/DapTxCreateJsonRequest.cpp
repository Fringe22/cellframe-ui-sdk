#include "DapTxCreateJsonRequest.h"
#include "CellframeNode.h"

DapTxCreateJsonRequest::DapTxCreateJsonRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapTxCreateJsonRequest::DapTxCreateJsonRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapTxCreateJsonRequest::requestToNode(const QVariantMap& a_params)
{
    QByteArray json = a_params.value(Dap::KeysParam::JSON).toByteArray();
    QString nodeUrl = getNodeUrl(a_params);
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString chain   = a_params.value(Dap::KeysParam::CHAIN).toString();


    QJsonDocument jsonCommand = QJsonDocument::fromJson(a_params.value(Dap::KeysParam::JSON).toString().toUtf8());
    if(json.isEmpty()) return getError(QString("The json is not specified"));
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));
    QJsonObject txStruct;
    txStruct.insert(Dap::KeysParam::CHAIN, chain);
    txStruct.insert(Dap::KeysParam::NET,    network);
    txStruct.insert("tx_obj", jsonCommand.object());

    QJsonDocument doc(txStruct);
    std::map<std::string, std::string> mapReq;
    mapReq["method"] = "tx_create_json";
    mapReq["arguments"] = doc.toJson().toStdString();

    auto result = QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->nodeCommand_MAP(mapReq));
    return result.toUtf8();
}
