#include "DapSharedTakeRequest.h"

DapSharedTakeRequest::DapSharedTakeRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSharedTakeRequest::DapSharedTakeRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSharedTakeRequest::requestToNode(const QVariantMap &params)
{
    QString nodeUrl = getNodeUrl(params);
    if (nodeUrl.isEmpty())
        nodeUrl = "local"; // Default to LOCAL_MODE if not specified

    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString txHash = params.value(Dap::KeysParam::TX_HASH).toString();
    QString toAddr = params.value(Dap::KeysParam::ADDR).toString();
    QString value = params.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = params.value(Dap::KeysParam::FEE).toString();
    QString hashFormat = params.value(Dap::KeysParam::HASH_FORMAT).toString();

    if (network.isEmpty())
    {
        return getError(QString("DapSharedTakeRequest requires parameter -net"));
    }
    if (walletName.isEmpty())
    {
        return getError(QString("DapSharedTakeRequest requires parameter -w"));
    }
    if (txHash.isEmpty())
    {
        return getError(QString("DapSharedTakeRequest requires parameter -tx"));
    }
    if (toAddr.isEmpty())
    {
        return getError(QString("DapSharedTakeRequest requires parameter -to_addr"));
    }
    if (value.isEmpty())
    {
        return getError(QString("DapSharedTakeRequest requires parameter -value"));
    }
    if (fee.isEmpty())
    {
        return getError(QString("DapSharedTakeRequest requires parameter -fee"));
    }

    QString command = QString("wallet shared take -net %1 -w %2 -tx %3 -to_addr %4 -value %5 -fee %6")
                          .arg(network, walletName, txHash, toAddr, value, fee);

    if (!hashFormat.isEmpty())
    {
        command += QString(" -H %1").arg(hashFormat);
    }

    return requestToNodeJSON(command, nodeUrl);
}
