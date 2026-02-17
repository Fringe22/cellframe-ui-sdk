#include "DapSharedRefillRequest.h"

DapSharedRefillRequest::DapSharedRefillRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSharedRefillRequest::DapSharedRefillRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSharedRefillRequest::requestToNode(const QVariantMap &params)
{
    QString nodeUrl = getNodeUrl(params);
    if (nodeUrl.isEmpty())
        nodeUrl = "local"; // Default to LOCAL_MODE if not specified

    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString value = params.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = params.value(Dap::KeysParam::FEE).toString();
    QString txHash = params.value(Dap::KeysParam::TX_HASH).toString();
    QString hashFormat = params.value(Dap::KeysParam::HASH_FORMAT).toString();

    if (network.isEmpty())
    {
        return getError(QString("DapSharedRefillRequest requires parameter -net"));
    }
    if (walletName.isEmpty())
    {
        return getError(QString("DapSharedRefillRequest requires parameter -w"));
    }
    if (value.isEmpty())
    {
        return getError(QString("DapSharedRefillRequest requires parameter -value"));
    }
    if (fee.isEmpty())
    {
        return getError(QString("DapSharedRefillRequest requires parameter -fee"));
    }
    if (txHash.isEmpty())
    {
        return getError(QString("DapSharedRefillRequest requires parameter -tx"));
    }

    QString command = QString("wallet shared refill -net %1 -w %2 -value %3 -fee %4 -tx %5")
                          .arg(network, walletName, value, fee, txHash);

    if (!hashFormat.isEmpty())
    {
        command += QString(" -H %1").arg(hashFormat);
    }

    return requestToNodeJSON(command, nodeUrl);
}
