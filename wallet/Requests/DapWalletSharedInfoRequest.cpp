#include "DapWalletSharedInfoRequest.h"
#include "DapRequestBase.h"
#include "CommandKeys.h"

DapWalletSharedInfoRequest::DapWalletSharedInfoRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapWalletSharedInfoRequest::requestToNode(const QVariantMap &params)
{
    QString nodeUrl = params.value(Dap::KeysParam::NODE_URL).toString();
    if (nodeUrl.isEmpty())
        return getError(QString("The node url is not specified."));

    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString txHash = params.value(Dap::KeysParam::TX_HASH).toString();
    QString hashFormat = params.value(Dap::KeysParam::HASH_FORMAT).toString();

    if (network.isEmpty())
    {
        return getError(QString("DapWalletSharedInfoRequest requires parameter -net"));
    }
    if (txHash.isEmpty())
    {
        return getError(QString("DapWalletSharedInfoRequest requires parameter -tx"));
    }

    // Build CLI command
    QString command = QString("wallet shared info -net %1 -tx %2").arg(network, txHash);

    if (!hashFormat.isEmpty())
    {
        command += QString(" -H %1").arg(hashFormat);
    }

    // Send command to node
    return requestToNodeJSON(command, nodeUrl);
}
