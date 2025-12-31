#include "DapTxCondHistoryRequest.h"

DapTxCondHistoryRequest::DapTxCondHistoryRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapTxCondHistoryRequest::DapTxCondHistoryRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapTxCondHistoryRequest::requestToNode(const QVariantMap& a_params)
{
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(net.isEmpty())
        return getError(QString("The net is not specified."));

    QString txHash = a_params.value(Dap::KeysParam::TX_HASH).toString();
    if(txHash.isEmpty())
        return getError(QString("The tx hash is not specified."));

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty())
        return getError(QString("The node url is not specified."));

    QString command = QString("tx_cond history -net %1 -tx %2").arg(net, txHash);

    // Optional parameter: action filter (all, refill, spend)
    QString action = a_params.value(Dap::KeysParam::ACTION).toString();
    if(!action.isEmpty())
    {
        command += QString(" -action %1").arg(action);
    }

    // Optional parameter: hash format
    QString hashFormat = a_params.value(Dap::KeysParam::HASH_FORMAT).toString();
    if(!hashFormat.isEmpty())
    {
        command += QString(" -H %1").arg(hashFormat);
    }

    return requestToNodeJSON(command, nodeUrl);
}
