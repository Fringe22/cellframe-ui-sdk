#include "DapTxCondInfoRequest.h"

DapTxCondInfoRequest::DapTxCondInfoRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapTxCondInfoRequest::DapTxCondInfoRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapTxCondInfoRequest::requestToNode(const QVariantMap& a_params)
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

    QString command = QString("tx_cond info -net %1 -tx %2").arg(net, txHash);

    // Optional parameter: hash format
    QString hashFormat = a_params.value(Dap::KeysParam::HASH_FORMAT).toString();
    if(!hashFormat.isEmpty())
    {
        command += QString(" -H %1").arg(hashFormat);
    }

    return requestToNodeJSON(command, nodeUrl);
}
