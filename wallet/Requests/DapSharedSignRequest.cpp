#include "DapSharedSignRequest.h"
#include "DapRequestBase.h"
#include "CommandKeys.h"

DapSharedSignRequest::DapSharedSignRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapSharedSignRequest::requestToNode(const QVariantMap &params)
{
    QString nodeUrl = params.value(Dap::KeysParam::NODE_URL).toString();
    if (nodeUrl.isEmpty())
        return getError(QString("The node url is not specified."));

    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    QString txHash = params.value(Dap::KeysParam::TX_HASH).toString();
    QString hashFormat = params.value(Dap::KeysParam::HASH_FORMAT).toString();

    if (network.isEmpty())
    {
        return getError(QString("DapSharedSignRequest requires parameter -net"));
    }
    if (txHash.isEmpty())
    {
        return getError(QString("DapSharedSignRequest requires parameter -tx"));
    }
    if (walletName.isEmpty() && certName.isEmpty())
    {
        return getError(QString("DapSharedSignRequest requires parameter -w or -cert"));
    }

    // Build CLI command
    QString command = QString("wallet shared sign -net %1 -tx %2").arg(network, txHash);

    if (!walletName.isEmpty())
    {
        command += QString(" -w %1").arg(walletName);
    }

    if (!certName.isEmpty())
    {
        command += QString(" -cert %1").arg(certName);
    }

    if (!hashFormat.isEmpty())
    {
        command += QString(" -H %1").arg(hashFormat);
    }

    // Send command to node
    return requestToNodeCLI(command, nodeUrl);
}